import type { RequestHandler } from 'express'
import { BookingModel, PropertyModel, UserModel } from '../../database'
import { Op } from 'sequelize'

interface BookingCreateRequest {
  propertyId: string
  guestId: string
  checkIn: string
  checkOut: string
  totalPrice: number
  currency: string
  status?: 'pending' | 'confirmed' | 'cancelled' | 'finished'
}

interface BookingResponse {
  id: string
  propertyId: string
  guestId: string
  checkIn: string
  checkOut: string
  totalPrice: number
  currency: string
  status: 'pending' | 'confirmed' | 'cancelled' | 'finished'
  createdAt: string
  updatedAt: string
}

function isValidUUID(uuid: string): boolean {
    const uuidRegex = /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/i
    return uuidRegex.test(uuid)
}

function isValidDate(dateString: string): boolean {
    const regex = /^\d{4}-\d{2}-\d{2}$/
    if (!regex.test(dateString)) return false
    const date = new Date(dateString)
    return date instanceof Date && !isNaN(date.getTime())
}

function isValidBookingStatus(status: string): status is 'pending' | 'confirmed' | 'cancelled' | 'finished' {
    return ['pending', 'confirmed', 'cancelled', 'finished'].includes(status)
}

function formatBookingResponse(booking: BookingModel): BookingResponse {
    return {
        id: booking.id,
        propertyId: booking.propertyId,
        guestId: booking.guestId,
        checkIn: booking.checkIn,
        checkOut: booking.checkOut,
        totalPrice: parseFloat(booking.totalPrice.toString()),
        currency: booking.currencyCode,
        status: booking.status,
        createdAt: booking.createdAt.toISOString(),
        updatedAt: booking.updatedAt.toISOString(),
    }
}

export const createBooking: RequestHandler = async function(req, res, next) {
    try {
        const body = req.body as BookingCreateRequest
        
        if (!body.propertyId || !body.guestId || !body.checkIn || !body.checkOut || body.totalPrice === undefined || !body.currency) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required fields: propertyId, guestId, checkIn, checkOut, totalPrice, currency',
            })
        }
        
        if (!isValidUUID(body.propertyId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid propertyId format',
            })
        }
        
        if (!isValidUUID(body.guestId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid guestId format',
            })
        }
        
        if (!isValidDate(body.checkIn)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid checkIn date format. Expected YYYY-MM-DD',
            })
        }

        if (!isValidDate(body.checkOut)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid checkOut date format. Expected YYYY-MM-DD',
            })
        }

        if (body.checkOut <= body.checkIn) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'checkOut must be after checkIn',
            })
        }

        if (typeof body.totalPrice !== 'number' || body.totalPrice < 0) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'totalPrice must be a non-negative number',
            })
        }

        if (typeof body.currency !== 'string' || body.currency.length !== 3) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'currency must be a 3-character code',
            })
        }
        
        const currencyCode = body.currency.toUpperCase()
        
        if (body.status && !isValidBookingStatus(body.status)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid status. Allowed values: pending, confirmed, cancelled, finished',
            })
        }

        const property = await PropertyModel.findByPk(body.propertyId)
        if (!property) {
            return res.status(404).json({
                code: 'property_not_found',
                message: 'Property not found',
            })
        }

        const guest = await UserModel.findByPk(body.guestId)
        if (!guest) {
            return res.status(404).json({
                code: 'guest_not_found',
                message: 'Guest not found',
            })
        }

        const conflictCount = await BookingModel.count({
            where: {
                propertyId: body.propertyId,
                status: { [Op.in]: ['pending', 'confirmed'] },
                checkIn: { [Op.lt]: body.checkOut },
                checkOut: { [Op.gt]: body.checkIn },
            },
        })

        if (conflictCount > 0) {
            return res.status(409).json({
                code: 'booking_conflict',
                message: 'The selected dates conflict with existing bookings',
            })
        }

        const booking = await BookingModel.create({
            propertyId: body.propertyId,
            guestId: body.guestId,
            checkIn: body.checkIn,
            checkOut: body.checkOut,
            totalPrice: body.totalPrice,
            currencyCode: currencyCode,
            status: body.status || 'pending',
        })
        
        return res.status(201).json(formatBookingResponse(booking))
    } catch (error) {
        next(error)
    }
}

export const getBooking: RequestHandler = async function(req, res, next) {
    try {
        const { id } = req.params
        
        if (!isValidUUID(id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid booking ID format',
            })
        }

        const booking = await BookingModel.findByPk(id)
        
        if (!booking) {
            return res.status(404).json({
                code: 'booking_not_found',
                message: 'Booking not found',
            })
        }
        
        return res.status(200).json(formatBookingResponse(booking))

    } catch (error) {
        next(error)
    }
}

export const getBookings: RequestHandler = async function(req, res, next) {
    try {
        const rawUserId = req.query.user_id as string | undefined
        const rawRole = req.query.role as string | undefined
        const rawPropertyId = req.query.property_id as string | undefined
        const rawStatus = req.query.status as string | undefined
        const rawLimit = req.query.limit as string | undefined
        const rawOffset = req.query.offset as string | undefined
        
        if (rawUserId && !isValidUUID(rawUserId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid user_id format',
            })
        }
        
        if (rawRole && rawRole !== 'guest' && rawRole !== 'host') {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid role parameter. Allowed values: guest, host',
            })
        }
        
        if (rawPropertyId && !isValidUUID(rawPropertyId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid property_id format',
            })
        }
        
        if (rawStatus && !isValidBookingStatus(rawStatus)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid status. Allowed values: pending, confirmed, cancelled, finished',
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
        
        const whereClause: Partial<BookingModel> = {}

        if (rawPropertyId) {
            whereClause.propertyId = rawPropertyId
        }

        
        if (rawStatus) {
            whereClause.status = rawStatus as any
        }
        
        if (rawUserId) {
            if (rawUserId && (!rawRole || rawRole === 'guest')) {
                whereClause.guestId = rawUserId
            }
        }

        let include = undefined;
        if (rawUserId && (!rawRole || rawRole === 'host')) {
            include = [{
                model: PropertyModel,
                as: 'property',
                where: {
                    hostId: rawUserId,
                }
            }]
        }
        
        const { count, rows } = await BookingModel.findAndCountAll({
            where: whereClause,
            include,
            limit,
            offset,
            order: [['createdAt', 'DESC'], ['id', 'ASC']],
        })
        
        return res.status(200).json({
            data: rows.map(formatBookingResponse),
            meta: {
                limit,
                offset,
                total: count,
            },
        })
    } catch (error) {
        console.log(error)
        next(error)
    }
}

export const updateBookingStatus: RequestHandler = async function(req, res, next) {
    try {
        const { id } = req.params
        const body = req.body as { status?: string }
        
        if (!isValidUUID(id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid booking ID format',
            })
        }

        if (!body.status) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required field: status',
            })
        }

        if (!isValidBookingStatus(body.status)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid status. Allowed values: pending, confirmed, cancelled, finished',
            })
        }

        const newStatus = body.status
        
        const booking = await BookingModel.findByPk(id)

        if (!booking) {
            return res.status(404).json({
                code: 'booking_not_found',
                message: 'Booking not found',
            })
        }

        const currentStatus = booking.status

        const validTransitions: Record<string, string[]> = {
            pending: ['confirmed', 'cancelled'],
            confirmed: ['cancelled', 'finished'],
            cancelled: [], 
            finished: [], 
        }

        console.log(currentStatus, newStatus)
        if (!validTransitions[currentStatus].includes(newStatus)) {
            console.log('wrong')
            return res.status(409).json({
                code: 'invalid_status_transition',
                message: `Cannot transition from ${currentStatus} to ${newStatus}`,
            })
        }

        
        if (newStatus === 'confirmed') {
            const conflictCount = await BookingModel.count({
                where: {
                    propertyId: booking.propertyId,
                    id: { [Op.ne]: booking.id },
                    status: { [Op.in]: ['pending', 'confirmed'] },
                    checkIn: { [Op.lt]: booking.checkOut },
                    checkOut: { [Op.gt]: booking.checkIn },
                },
            })

            if (conflictCount > 0) {
                return res.status(409).json({
                    code: 'booking_conflict',
                    message: 'The selected dates conflict with existing bookings',
                })
            }
        }

        booking.status = newStatus
        const updatedBooking = await booking.save()
        
        return res.status(200).json(formatBookingResponse(updatedBooking))
    } catch (error) {
        next(error)
    }
}
