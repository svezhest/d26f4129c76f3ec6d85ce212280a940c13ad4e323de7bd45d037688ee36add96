import type { Request, Response, NextFunction } from 'express'


interface SequelizeError extends Error {
  name: string
  errors?: Array<{
    message: string
    type: string
    path: string
    value: any
  }>
}

export const errorHandler = function(
    err: unknown,
    req: Request,
    res: Response,
    next: NextFunction
) {
    
    if (res.headersSent) {
        return next(err)
    }

    
    if (err && typeof err === 'object' && 'name' in err) {
        const sequelizeError = err as SequelizeError

        
        if (sequelizeError.name === 'SequelizeUniqueConstraintError') {
            return res.status(409).json({
                code: 'email_already_exists',
                message: 'Email is already taken',
            })
        }

        
        if (sequelizeError.name === 'SequelizeValidationError') {
            const details = sequelizeError.errors?.map(e => ({
                field: e.path,
                message: e.message,
                value: e.value,
            }))

            return res.status(400).json({
                code: 'validation_error',
                message: sequelizeError.message,
                details,
            })
        }

        
        if (sequelizeError.name === 'SequelizeForeignKeyConstraintError') {
            return res.status(400).json({
                code: 'foreign_key_error',
                message: 'Referenced record does not exist',
            })
        }

        
        if (sequelizeError.name === 'SequelizeDatabaseError') {
            console.error('Database error:', sequelizeError)
            return res.status(500).json({
                code: 'database_error',
                message: 'Database operation failed',
            })
        }
    }

    
    if (err && typeof err === 'object' && 'message' in err) {
        const statusCode = res.statusCode !== 200 ? res.statusCode : 500
        return res.status(statusCode).json({
            code: 'error',
            message: (err as Error).message,
        })
    }

    
    if (typeof err === 'string') {
        const statusCode = res.statusCode !== 200 ? res.statusCode : 500
        return res.status(statusCode).json({
            code: 'error',
            message: err,
        })
    }

    
    console.error('Unhandled error:', err)
    res.status(500).json({
        code: 'internal_error',
        message: 'Internal server error',
    })
}
