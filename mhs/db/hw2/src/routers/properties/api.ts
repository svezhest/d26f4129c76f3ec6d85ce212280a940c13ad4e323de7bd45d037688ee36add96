import type { RequestHandler } from 'express'
import {
    PropertyModel,
    UserModel,
} from '../../database'
import { sequelize } from '../../database/sequelize'
import type { Order } from 'sequelize'
import { Op, QueryTypes } from 'sequelize'


interface AddressRequest {
  line1?: string
  line2?: string
  city: string
  country: string
  latitude?: number
  longitude?: number
}

interface PropertyCreateRequest {
  hostId: string
  title: string
  description?: string
  type: 'apartment' | 'house' | 'room' | 'studio' | 'villa' | 'other'
  capacity: number
  basePrice: number
  currency: string
  address: AddressRequest
  amenities?: string[]
  maxGuests?: number
  cleaningFee?: number
}

interface AddressResponse {
  line1: string | null
  line2: string | null
  city: string
  country: string
  latitude: number | null
  longitude: number | null
}

interface PropertyResponse {
  id: string
  hostId: string
  title: string
  description: string | null
  type: 'apartment' | 'house' | 'room' | 'studio' | 'villa' | 'other'
  capacity: number
  basePrice: number
  currency: string
  address: AddressResponse
  amenities: string[]
  maxGuests: number | null
  cleaningFee: number | null
  avgRating: number | null
  reviewCount: number
  createdAt: string
  updatedAt: string
}


function isValidUUID(uuid: string): boolean {
    const uuidRegex = /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/i
    return uuidRegex.test(uuid)
}

function isValidPropertyType(type: string): type is 'apartment' | 'house' | 'room' | 'studio' | 'villa' | 'other' {
    return ['apartment', 'house', 'room', 'studio', 'villa', 'other'].includes(type)
}

function isValidCountryCode(code: string): boolean {
    return /^[A-Z]{2}$/.test(code)
}


function isValidDate(dateString: string): boolean {
    const regex = /^\d{4}-\d{2}-\d{2}$/
    if (!regex.test(dateString)) return false
    const date = new Date(dateString)
    return date instanceof Date && !isNaN(date.getTime())
}


function parseAmenities(amenitiesString: string): string[] {
    return amenitiesString
        .split(',')
        .map(a => a.trim().toLowerCase())
        .filter(a => a.length > 0)
}


function formatPropertyResponse(property: PropertyModel): PropertyResponse {
    return {
        id: property.id,
        hostId: property.hostId,
        title: property.title,
        description: property.description,
        type: property.type,
        capacity: property.capacity,
        basePrice: property.basePrice,
        currency: property.currencyCode,
        address: {
            line1: property.addressLine1,
            line2: property.addressLine2,
            city: property.addressCity,
            country: property.addressCountry,
            latitude: property.addressLatitude,
            longitude: property.addressLongitude,
        },
        amenities: property.amenities || [],
        maxGuests: property.maxGuests,
        cleaningFee: property.cleaningFee,
        avgRating: property.avgRating,
        reviewCount: property.reviewCount || 0,
        createdAt: property.createdAt.toISOString(),
        updatedAt: property.updatedAt.toISOString(),
    }
}


export const createProperty: RequestHandler = async function(req, res, next) {
    try {
        const body = req.body as PropertyCreateRequest
        
        if (
            !body.hostId 
          || !body.title 
          || !body.type 
          || !body.capacity 
          || body.basePrice === undefined 
          || !body.currency 
          || !body.address
        ) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required fields: hostId, title, type, capacity, basePrice, currency, address',
            })
        }

        
        if (!isValidUUID(body.hostId)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid hostId format',
            })
        }

        
        if (body.title.trim().length < 3) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'title must be at least 3 characters long',
            })
        }

        
        if (!isValidPropertyType(body.type)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid property type. Allowed values: apartment, house, room, studio, villa, other',
            })
        }

        
        if (body.capacity < 1) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'capacity must be at least 1',
            })
        }

        
        if (body.basePrice < 0) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'basePrice must be non-negative',
            })
        }

        
        if (body.currency.length !== 3) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'currency must be exactly 3 characters',
            })
        }

        
        if (body.maxGuests !== undefined && body.maxGuests < 1) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'maxGuests must be at least 1',
            })
        }

        
        if (body.cleaningFee !== undefined && body.cleaningFee < 0) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'cleaningFee must be non-negative',
            })
        }

        
        if (!body.address.city || !body.address.country) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'address.city and address.country are required',
            })
        }

        
        const countryCode = body.address.country.toUpperCase()
        if (!isValidCountryCode(countryCode)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'address.country must be a 2-letter country code (ISO 3166-1 alpha-2)',
            })
        }

        const host = await UserModel.findByPk(body.hostId)

        if (!host?.isHost) {
            return res.status(404).json({
                code: 'host_not_found',
                message: 'Host not found',
            })
        }
        
        let amenitiesArray: string[] = []
        if (Array.isArray(body.amenities) && body.amenities.length > 0) {
            amenitiesArray = body.amenities.map(a => a.toLowerCase())
        }

        const property = await PropertyModel.create({
            hostId: body.hostId,
            title: body.title,
            description: body.description || null,
            type: body.type,
            capacity: body.capacity,
            basePrice: body.basePrice,
            currencyCode: body.currency.toUpperCase(),
            maxGuests: body.maxGuests || null,
            cleaningFee: body.cleaningFee || null,
            amenities: amenitiesArray,
            addressCity: body.address.city,
            addressCountry: countryCode,
            addressLatitude: body.address.latitude || null,
            addressLongitude: body.address.longitude || null,
            addressLine1: body.address.line1 || null,
            addressLine2: body.address.line2 || null,
        })

        const response = formatPropertyResponse(property)
        return res.status(201).json(response)
    } catch (error) {
        next(error)
    }
}


const validSortValues = ['price_asc', 'price_desc', 'rating_desc', 'rating_asc', 'created_desc']

export const listProperties: RequestHandler = async function(req, res, next) {
    try {
        const {
            host_id,
            city,
            type,
            min_price,
            max_price,
            amenities,
            sort = 'created_desc',
            limit = 20,
            offset = 0,
        } = req.query

        
        if (host_id && typeof host_id === 'string' && !isValidUUID(host_id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid host_id format',
            })
        }

        if (type && typeof type === 'string' && !isValidPropertyType(type)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid property type. Allowed values: apartment, house, room, studio, villa, other',
            })
        }

        const parsedLimit = Math.min(Math.max(1, parseInt(String(limit), 10) || 20), 100)
        const parsedOffset = Math.max(0, parseInt(String(offset), 10) || 0)

        if (min_price !== undefined && (isNaN(Number(min_price)) || Number(min_price) < 0)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'min_price must be a non-negative number',
            })
        }

        if (max_price !== undefined && (isNaN(Number(max_price)) || Number(max_price) < 0)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'max_price must be a non-negative number',
            })
        }

        if (sort && !validSortValues.includes(String(sort))) {
            return res.status(400).json({
                code: 'validation_error',
                message: `Invalid sort value. Allowed values: ${validSortValues.join(', ')}`,
            })
        }

        
        const whereConditions: Partial<PropertyModel> = {}
    
        if (host_id && typeof host_id === 'string') {
            whereConditions.hostId = host_id
        }

        if (type && typeof type === 'string') {
            whereConditions.type = type as "apartment" | "house" | "room" | "studio" | "villa" | "other"
        }

        if (min_price !== undefined || max_price !== undefined) {
            whereConditions.basePrice = {} as any
            if (min_price !== undefined) {
                (whereConditions.basePrice as any)[Op.gte] = Number(min_price)
            }
            if (max_price !== undefined) {
                (whereConditions.basePrice as any)[Op.lte] = Number(max_price)
            }
        }

        
        if (amenities && typeof amenities === 'string') {
            const amenityNames = parseAmenities(amenities)
      
            if (amenityNames.length > 0) {
                whereConditions.amenities = {
                    [Op.contains]: amenityNames,
                } as any
            }
        }
        
        if (city && typeof city === 'string') {
            whereConditions.addressCity = city
        }

        
        let order: Order = []
        switch (sort) {
        case 'price_asc':
            order = [['basePrice', 'ASC']]
            break
        case 'price_desc':
            order = [['basePrice', 'DESC']]
            break
        case 'rating_desc':
            order = [['avgRating', 'DESC NULLS LAST']]
            break
        case 'rating_asc':
            order = [['avgRating', 'ASC NULLS LAST']]
            break
        case 'created_desc':
        default:
            order = [['createdAt', 'DESC']]
        }

        
        const { rows: properties, count: total} = await PropertyModel.findAndCountAll({
            where: whereConditions,
            order,
            limit: parsedLimit,
            offset: parsedOffset,
        })

        
        const data = properties.map(p => formatPropertyResponse(p))

        return res.status(200).json({
            data,
            meta: {
                limit: parsedLimit,
                offset: parsedOffset,
                total,
            },
        })

    } catch (error) {
        next(error)
    }
}


export const searchProperties: RequestHandler = async function(req, res, next) {
    try {
        const {
            city,
            check_in,
            check_out,
            guests,
            min_price,
            max_price,
            amenities,
            sort = 'price_asc',
            limit = 20,
            offset = 0,
        } = req.query

        if (!city || typeof city !== 'string') {
            return res.status(400).json({
                code: 'missing_required_param',
                message: 'city is required',
            })
        }

        if (!check_in || typeof check_in !== 'string') {
            return res.status(400).json({
                code: 'missing_required_param',
                message: 'check_in is required',
            })
        }

        if (!check_out || typeof check_out !== 'string') {
            return res.status(400).json({
                code: 'missing_required_param',
                message: 'check_out is required',
            })
        }
        
        if (!isValidDate(check_in)) {
            return res.status(400).json({
                code: 'invalid_date_format',
                message: 'check_in must be in YYYY-MM-DD format',
            })
        }

        if (!isValidDate(check_out)) {
            return res.status(400).json({
                code: 'invalid_date_format',
                message: 'check_out must be in YYYY-MM-DD format',
            })
        }

        if (new Date(check_out) <= new Date(check_in)) {
            return res.status(400).json({
                code: 'invalid_date_range',
                message: 'check_out must be after check_in',
            })
        }

        const parsedLimit = Math.min(Math.max(1, parseInt(String(limit), 10) || 20), 100)
        const parsedOffset = Math.max(0, parseInt(String(offset), 10) || 0)

        if (guests !== undefined && (isNaN(Number(guests)) || Number(guests) < 1)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'guests must be at least 1',
            })
        }

        if (min_price !== undefined && (isNaN(Number(min_price)) || Number(min_price) < 0)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'min_price must be a non-negative number',
            })
        }

        if (max_price !== undefined && (isNaN(Number(max_price)) || Number(max_price) < 0)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'max_price must be a non-negative number',
            })
        }

        const validSortValues = ['price_asc', 'price_desc', 'rating_desc', 'rating_asc']
        if (sort && !validSortValues.includes(String(sort))) {
            return res.status(400).json({
                code: 'validation_error',
                message: `Invalid sort value. Allowed values: ${validSortValues.join(', ')}`,
            })
        }
        
        let amenityNamesArray: string[] = []
        if (amenities && typeof amenities === 'string') {
            const amenityNames = parseAmenities(amenities)

            if (amenityNames.length > 0) {
                amenityNamesArray = amenityNames
            }
        }

        const whereClause = {
            addressCity: city,
            id: {
                [Op.notIn]: sequelize.literal(`(
                    SELECT DISTINCT property_id FROM bookings
                    WHERE status IN ('confirmed', 'finished')
                    AND check_in < ${sequelize.escape(check_out)}
                    AND check_out > ${sequelize.escape(check_in)}
                )`)
            }
        }

        if (guests !== undefined) {
            (whereClause as any).capacity = { [Op.gte]: Number(guests) }
        }

        if (min_price !== undefined || max_price !== undefined) {
            (whereClause as any).basePrice = {}
            if (min_price !== undefined) {
                (whereClause as any).basePrice[Op.gte] = Number(min_price)
            }
            if (max_price !== undefined) {
                (whereClause as any).basePrice[Op.lte] = Number(max_price)
            }
        }

        if (amenityNamesArray.length > 0) {
            // baseQuery += ' AND p.amenities @> ARRAY[:amenities]::text[]'
            // replacements.amenities = amenityNamesArray
            (whereClause as any).amenities = { [Op.contains]: amenityNamesArray }
        }

        let orderClause: Order | undefined = undefined
        switch (sort) {
            case 'price_asc':
                orderClause = [['basePrice', 'ASC']]
                break
            case 'price_desc':
                orderClause = [['basePrice', 'DESC']]
                break
            case 'rating_desc':
                orderClause = [['avgRating', 'DESC NULLS LAST']]
                break
            case 'rating_asc':
                orderClause = [['avgRating', 'ASC NULLS LAST']]
                break
            default:
                orderClause = [['basePrice', 'ASC']]
        }
        
        const { rows: properties, count: total } = await PropertyModel.findAndCountAll({
            where: whereClause,
            limit: parsedLimit,
            offset: parsedOffset,
            order: orderClause,
        })
        
        const data = properties.map(p => {
            const formatted = formatPropertyResponse(p)
            return {
                ...formatted,
                isAvailable: true,
            }
        })

        return res.status(200).json({
            data,
            meta: {
                limit: parsedLimit,
                offset: parsedOffset,
                total,
            },
        })

    } catch (error) {
        console.log(error)
        next(error)
    }
}


export const getProperty: RequestHandler = async function(req, res, next) {
    try {
        const { id } = req.params
        if (!isValidUUID(id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid property ID format',
            })
        }
        const property = await PropertyModel.findByPk(id)
        
        if (!property) {
            return res.status(404).json({
                code: 'property_not_found',
                message: 'Property not found',
            })
        }
        
        const response = formatPropertyResponse(property)
        return res.status(200).json(response)

    } catch (error) {
        next(error)
    }
}
