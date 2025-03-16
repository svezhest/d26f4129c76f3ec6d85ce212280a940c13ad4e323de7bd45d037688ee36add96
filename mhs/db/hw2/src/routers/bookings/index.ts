import { Router } from 'express'
import { createBooking, getBooking, getBookings, updateBookingStatus } from './api'

export const bookingsRouter = Router()

bookingsRouter.post('/', createBooking)
bookingsRouter.get('/', getBookings)
bookingsRouter.get('/:id', getBooking)
bookingsRouter.patch('/:id', updateBookingStatus)
