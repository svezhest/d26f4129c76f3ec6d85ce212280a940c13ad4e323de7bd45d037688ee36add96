import dotenv from 'dotenv'
dotenv.config()
import { Sequelize } from 'sequelize'

const database = process.env.POSTGRES_DB
const username = process.env.POSTGRES_USER
const password = process.env.POSTGRES_PASSWORD
const port = process.env.DB_PORT
const host = process.env.DB_HOST

if (!database) {
    throw new Error('Не указано POSTGRES_DB')
}
if (!username) {
    throw new Error('Не указано POSTGRES_USER')
}
if (!password) {
    throw new Error('Не указано POSTGRES_PASSWORD')
}
if (!port) {
    throw new Error('Не указан DB_PORT')
}
if (!host) {
    throw new Error('Не указан DB_HOST')
}

export const sequelize = new Sequelize(database, username, password, {
    host,
    port: Number(port),
    dialect: 'postgres',
    logging: process.env.IS_DEV === 'true',
})
