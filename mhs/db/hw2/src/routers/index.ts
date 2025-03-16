import { Router } from 'express'

import { usersRouter } from './users'
import { reviewsRouter } from './reviews'
import { propertiesRouter } from './properties'
import { paymentsRouter } from './payments'
import { bookingsRouter } from './bookings'
import { swaggerRouter } from './swagger'

export const appRouter = Router()
appRouter.use('/users', usersRouter)
appRouter.use('/reviews', reviewsRouter)
appRouter.use('/properties', propertiesRouter)
appRouter.use('/payments', paymentsRouter)
appRouter.use('/bookings', bookingsRouter)
appRouter.use('/swagger', swaggerRouter)

