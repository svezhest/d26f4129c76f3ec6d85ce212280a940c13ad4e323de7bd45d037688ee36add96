import { Router } from 'express'
import { createReview, listReviews } from './api'

export const reviewsRouter = Router()

reviewsRouter.post('/', createReview)
reviewsRouter.get('/', listReviews)
