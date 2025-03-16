import { Router } from 'express'
import { createProperty, getProperty, listProperties, searchProperties } from './api'

export const propertiesRouter = Router()

propertiesRouter.post('/', createProperty)
propertiesRouter.get('/search', searchProperties)
propertiesRouter.get('/:id', getProperty)
propertiesRouter.get('/', listProperties)
