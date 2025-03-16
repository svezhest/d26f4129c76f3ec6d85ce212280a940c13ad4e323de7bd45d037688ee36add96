import type { RequestHandler } from 'express'
import { PaymentModel, BookingModel } from '../../database'
import { sequelize } from '../../database/sequelize'

interface PaymentCreateRequest {
  bookingId: string
  amount: number
  currency: string
  method?: string
}

interface PaymentResponse {
  id: string
  bookingId: string
  amount: number
  currency: string
  method?: string
  status: 'pending' | 'authorized' | 'captured' | 'failed' | 'refunded'
  processedAt?: string
  createdAt: string
  updatedAt: string
}

function isValidUUID(uuid: string): boolean {
    const uuidRegex = /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/i
    return uuidRegex.test(uuid)
}

function isValidPaymentStatus(status: string): status is 'pending' | 'authorized' | 'captured' | 'failed' | 'refunded' {
    return ['pending', 'authorized', 'captured', 'failed', 'refunded'].includes(status)
}

function formatPaymentResponse(payment: PaymentModel): PaymentResponse {
    const response: PaymentResponse = {
        id: payment.id,
        bookingId: payment.bookingId,
        amount: parseFloat(payment.amount.toString()),
        currency: payment.currencyCode,
        status: payment.status,
        createdAt: payment.createdAt.toISOString(),
        updatedAt: payment.updatedAt.toISOString(),
    }

    if (payment.method) {
        response.method = payment.method
    }

    if (payment.processedAt) {
        response.processedAt = payment.processedAt.toISOString()
    }

    return response
}

export const createPayment: RequestHandler = async function(req, res, next) {
    try {
        const body = req.body as PaymentCreateRequest
        
        if (!body.bookingId || body.amount === undefined || !body.currency) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required fields: bookingId, amount, currency',
            })
        }
        
        if (!isValidUUID(body.bookingId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid bookingId format',
            })
        }

        if (typeof body.amount !== 'number' || body.amount < 0) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'amount must be a non-negative number',
            })
        }
        
        if (typeof body.currency !== 'string' || body.currency.length !== 3) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'currency must be a 3-character code',
            })
        }

        const currencyCode = body.currency.toUpperCase()
        
        const booking = await BookingModel.findByPk(body.bookingId)
        if (!booking) {
            return res.status(404).json({
                code: 'booking_not_found',
                message: 'Booking not found',
            })
        }

        const existingPayment = await PaymentModel.findOne({
            where: {
                bookingId: body.bookingId,
            },
        })

        if (existingPayment) {
            return res.status(409).json({
                code: 'payment_already_exists',
                message: 'Payment for this booking already exists',
            })
        }
        
        const payment = await PaymentModel.create({
            bookingId: body.bookingId,
            amount: body.amount,
            currencyCode: currencyCode,
            method: body.method || null,
            status: 'pending',
        })
        
        return res.status(201).json(formatPaymentResponse(payment))
    } catch (error) {
        next(error)
    }
}

export const getPayments: RequestHandler = async function(req, res, next) {
    try {
        
        const rawBookingId = req.query.booking_id as string | undefined
        const rawStatus = req.query.status as string | undefined
        const rawLimit = req.query.limit as string | undefined
        const rawOffset = req.query.offset as string | undefined

        if (rawBookingId && !isValidUUID(rawBookingId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid booking_id format',
            })
        }
        
        if (rawStatus && !isValidPaymentStatus(rawStatus)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid status. Allowed values: pending, authorized, captured, failed, refunded',
            })
        }

        let limit = 20 
        if (rawLimit !== undefined) {
            const parsedLimit = parseInt(rawLimit, 10)
            if (isNaN(parsedLimit) || parsedLimit < 1 || parsedLimit > 100) {
                return res.status(400).json({
                    code: 'validation_error',
                    message: 'limit must be an integer between 1 and 100',
                })
            }
            limit = parsedLimit
        }

        let offset = 0 
        if (rawOffset !== undefined) {
            const parsedOffset = parseInt(rawOffset, 10)
            if (isNaN(parsedOffset) || parsedOffset < 0) {
                return res.status(400).json({
                    code: 'validation_error',
                    message: 'offset must be a non-negative integer',
                })
            }
            offset = parsedOffset
        }
        
        const whereClause: Partial<PaymentModel> = {}

        if (rawBookingId) {
            whereClause.bookingId = rawBookingId
        }

        if (rawStatus) {
            whereClause.status = rawStatus as any
        }

        const { count, rows } = await PaymentModel.findAndCountAll({
            where: whereClause as any,
            limit,
            offset,
            order: [['createdAt', 'DESC'], ['id', 'ASC']],
        })

        return res.status(200).json({
            data: rows.map(formatPaymentResponse),
            meta: {
                limit,
                offset,
                total: count,
            },
        })

    } catch (error) {
        next(error)
    }
}

export const updatePaymentStatus: RequestHandler = async function(req, res, next) {
    try {
        const { id } = req.params
        const body = req.body as { status?: string }
        
        if (!isValidUUID(id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid payment ID format',
            })
        }

        if (!body.status) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required field: status',
            })
        }

        if (!isValidPaymentStatus(body.status)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid status. Allowed values: pending, authorized, captured, failed, refunded',
            })
        }

        const newStatus = body.status

        const payment = await PaymentModel.findByPk(id)

        if (!payment) {
            return res.status(404).json({
                code: 'payment_not_found',
                message: 'Payment not found',
            })
        }

        payment.status = newStatus
        
        if (['captured', 'failed', 'refunded'].includes(newStatus) && !payment.processedAt) {
            payment.processedAt = new Date()
        }
        
        const updatedPayment = await payment.save()

        return res.status(200).json(formatPaymentResponse(updatedPayment))
    } catch (error) {
        next(error)
    }
}


export const getPayment: RequestHandler = async function(req, res, next) {
    try {
        const { id } = req.params

        
        if (!isValidUUID(id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid payment ID format',
            })
        }

        
        const payment = await PaymentModel.findByPk(id)

        
        if (!payment) {
            return res.status(404).json({
                code: 'payment_not_found',
                message: 'Payment not found',
            })
        }

        
        return res.status(200).json(formatPaymentResponse(payment))

    } catch (error) {
        next(error)
    }
}
