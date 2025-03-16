import { Router } from 'express'
import { getUsers, createUser, getUser } from './api'

export const usersRouter = Router()

usersRouter.get('/', getUsers)
usersRouter.post('/', createUser)
usersRouter.get('/:id', getUser)
