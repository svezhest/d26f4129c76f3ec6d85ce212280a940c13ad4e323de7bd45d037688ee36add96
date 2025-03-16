import type { RequestHandler } from 'express'
import { UserModel } from '../../database'
import { sequelize } from '../../database/sequelize'
import { Op } from 'sequelize'


interface UserCreateRequest {
  email: string
  fullName: string
  phone?: string
  roles: Array<'guest' | 'host'>
}

interface UserResponse {
  id: string
  email: string
  fullName: string
  phone: string | null
  roles: Array<'guest' | 'host'>
  createdAt: string
  updatedAt: string
}


function isValidEmail(email: string): boolean {
    const emailRegex = /^[^\s@]+@[^\s@]+\.[^\s@]+$/
    return emailRegex.test(email)
}

function isValidUUID(uuid: string): boolean {
    const uuidRegex = /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/i
    return uuidRegex.test(uuid)
}

function isValidRole(role: string): role is 'guest' | 'host' {
    return role === 'guest' || role === 'host'
}


function formatUserResponse(user: UserModel): UserResponse {
    const roles: ('guest' | 'host')[] = [];

    if (user.isGuest) {
        roles.push('guest')
    }

    if (user.isHost) {
        roles.push('host')
    }
    
    return {
        id: user.id,
        email: user.email,
        fullName: user.fullName,
        phone: user.phone,
        roles,
        createdAt: user.createdAt.toISOString(),
        updatedAt: user.updatedAt.toISOString(),
    }
}


export const createUser: RequestHandler = async function(req, res, next) {
    try {
        const body = req.body as UserCreateRequest

        if (!body.email || !body.fullName || !body.roles) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Missing required fields: email, fullName, roles',
            })
        }
        
        if (!isValidEmail(body.email)) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'Invalid email format',
            })
        }

        
        if (body.fullName.trim().length === 0) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'fullName cannot be empty',
            })
        }

        
        if (!Array.isArray(body.roles) || body.roles.length === 0) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'roles must be a non-empty array',
            })
        }

        
        const uniqueRoles = [...new Set(body.roles)]
        if (uniqueRoles.length !== body.roles.length) {
            return res.status(400).json({
                code: 'validation_error',
                message: 'roles must contain unique values',
            })
        }

        
        for (const role of body.roles) {
            if (!isValidRole(role)) {
                return res.status(400).json({
                    code: 'validation_error',
                    message: `Invalid role: ${role}. Allowed values: guest, host`,
                })
            }
        }

        const existingUser = await UserModel.findOne({
            where: sequelize.where(
                sequelize.col('email'),
                body.email.toLowerCase(),
            ),
        })

        if (existingUser) {
            return res.status(409).json({
                code: 'email_already_exists',
                message: 'Email is already taken',
            })
        }


        const user = await UserModel.create({
            email: body.email.toLowerCase(),
            fullName: body.fullName,
            phone: body.phone || null,
            isGuest: body.roles.includes('guest'),
            isHost: body.roles.includes('host'),
        })
        
        return res.status(201).json(formatUserResponse(user))
    } catch (error) {
        next(error)
    }
}


export const getUser: RequestHandler = async function(req, res, next) {
    try {
        const { id } = req.params

        if (!isValidUUID(id)) {
            return res.status(400).json({
                code: 'invalid_uuid',
                message: 'Invalid user ID format',
            })
        }
        
        const user = await UserModel.findByPk(id)

        if (!user) {
            return res.status(404).json({
                code: 'user_not_found',
                message: 'User not found',
            })
        }

        return res.status(200).json(formatUserResponse(user))
    } catch (error) {
        next(error)
    }
}


export const getUsers: RequestHandler = async function(req, res, next) {
    try {
    
        const rawRole = req.query.role as string | undefined
        const rawLimit = req.query.limit as string | undefined
        const rawOffset = req.query.offset as string | undefined

        
        let role: 'guest' | 'host' | undefined
        if (rawRole) {
            if (rawRole !== 'guest' && rawRole !== 'host') {
                return res.status(400).json({
                    code: 'validation_error',
                    message: 'Invalid role parameter. Allowed values: guest, host',
                })
            }
            role = rawRole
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
        
        const where: any = {}
        if (role === 'guest') {
            where.isGuest = true
        }
        if (role === 'host') {
            where.isHost = true
        }
        
        const { count, rows } = await UserModel.findAndCountAll({
            where,
            limit,
            offset,
            order: [['createdAt', 'DESC'], ['id', 'ASC']],
        })

        return res.status(200).json({
            data: rows.map(formatUserResponse),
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
