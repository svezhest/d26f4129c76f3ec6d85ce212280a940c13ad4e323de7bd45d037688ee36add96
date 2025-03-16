import dotenv from 'dotenv'
dotenv.config()

import express from 'express'
import { addMiddlewares } from './middlewares'
import { initDatabase } from './database'

const app = express()
addMiddlewares(app)

const startServer = async () => {
    const port = process.env.SERVER_PORT || '8080'
    app.listen(port)
    console.log(`Сервер запущен на http://localhost:${port}`)
    await initDatabase()
    console.log(`Сервер готов и работает на http://localhost:${port}`)
    return app
}

export const server = startServer()
