import { Router } from 'express'
import { createPayment, getPayment, getPayments, updatePaymentStatus } from './api'

export const paymentsRouter = Router()

paymentsRouter.post('/', createPayment)
paymentsRouter.get('/', getPayments)
paymentsRouter.get('/:id', getPayment)
paymentsRouter.patch('/:id', updatePaymentStatus)
