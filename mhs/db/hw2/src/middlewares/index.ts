import express from 'express'

import { appRouter } from './../routers'
import { errorHandler } from './errors'

import type { Express } from 'express'

export function addMiddlewares(app: Express) {
    app.use(express.json())

    app.use('', appRouter)

    app.use(errorHandler)
}
