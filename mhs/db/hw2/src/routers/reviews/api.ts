import type { RequestHandler } from 'express'
import { ReviewModel, BookingModel, PropertyModel, UserModel } from '../../database'

interface ReviewCreateRequest {
  propertyId: string
  bookingId: string
  guestId: string
  rating: number
  comment?: string
}

interface ReviewResponse {
  id: string
  propertyId: string
  bookingId: string
  guestId: string
  rating: number
  comment: string | null
  createdAt: string
}

function isValidUUID(uuid: string): boolean {
    const uuidRegex = /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/i
    return uuidRegex.test(uuid)
}

function formatReviewResponse(review: ReviewModel): ReviewResponse {
    return {
        id: review.id,
        propertyId: (review as any).propertyId || (review as any).booking?.propertyId,
        bookingId: review.bookingId,
        guestId: review.guestId,
        rating: review.rating,
        comment: review.comment,
        createdAt: review.createdAt.toISOString(),
    }
}

export const createReview: RequestHandler = async function(req, res, next) {
    try {
        const body = req.body as ReviewCreateRequest
        
        if (!body.propertyId || !body.bookingId || !body.guestId || body.rating === undefined) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required fields: propertyId, bookingId, guestId, rating',
            })
        }
        
        if (!isValidUUID(body.propertyId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid propertyId format',
            })
        }

        if (!isValidUUID(body.bookingId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid bookingId format',
            })
        }

        if (!isValidUUID(body.guestId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid guestId format',
            })
        }
        
        if (!Number.isInteger(body.rating) || body.rating < 1 || body.rating > 5) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'rating must be an integer between 1 and 5',
            })
        }
        
        if (body.comment !== undefined && body.comment !== null) {
            if (typeof body.comment !== 'string') {
                return res.status(400).json({
                    code: 'validation_error',
                    message: 'comment must be a string',
                })
            }
            if (body.comment.length > 1000) {
                return res.status(400).json({
                    code: 'validation_error',
                    message: 'comment must not exceed 1000 characters',
                })
            }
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

        const booking = await BookingModel.findByPk(body.bookingId)
        if (!booking) {
            return res.status(404).json({
                code: 'booking_not_found',
                message: 'Booking not found',
            })
        }
        
        if (booking.propertyId !== body.propertyId) {
            return res.status(400).json({
                code: 'booking_property_mismatch',
                message: 'Booking does not belong to the specified property',
            })
        }
        
        if (booking.guestId !== body.guestId) {
            return res.status(400).json({
                code: 'booking_guest_mismatch',
                message: 'Booking does not belong to the specified guest',
            })
        }

        if (booking.status !== 'finished') {
            return res.status(409).json({
                code: 'booking_not_finished',
                message: 'Review is only allowed for finished bookings',
            })
        }
        
        const existingReview = await ReviewModel.findOne({ where: { bookingId: body.bookingId } })

        if (existingReview) {
            return res.status(409).json({
                code: 'review_already_exists',
                message: 'Review for this booking already exists',
            })
        }
        
        const review = await ReviewModel.create({
            bookingId: body.bookingId,
            guestId: body.guestId,
            rating: body.rating,
            comment: body.comment || null,
        });
        (review as any).booking = booking;

        return res.status(201).json(formatReviewResponse(review))

    } catch (error) {
        next(error)
    }
}


export const listReviews: RequestHandler = async function(req, res, next) {
    try {
        const rawPropertyId = req.query.property_id as string | undefined
        const rawGuestId = req.query.guest_id as string | undefined
        const rawLimit = req.query.limit as string | undefined
        const rawOffset = req.query.offset as string | undefined
        
        if (rawPropertyId && !isValidUUID(rawPropertyId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid property_id format',
            })
        }

        if (rawGuestId && !isValidUUID(rawGuestId)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid guest_id format',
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
        
        const whereClause: Partial<ReviewModel> = {}

        if (rawPropertyId) {
            (whereClause as any)['$booking.property_id$'] = rawPropertyId
        }

        if (rawGuestId) {
            whereClause.guestId = rawGuestId
        }

        const { count, rows } = await ReviewModel.findAndCountAll({
            where: whereClause,
            include: [{
                model: BookingModel,
                as: 'booking',
                attributes: ['propertyId'],
                required: true,
            }],
            limit,
            offset,
            order: [['createdAt', 'DESC'], ['id', 'ASC']],
            distinct: true,
        })

        
        return res.status(200).json({
            data: rows.map(formatReviewResponse),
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
