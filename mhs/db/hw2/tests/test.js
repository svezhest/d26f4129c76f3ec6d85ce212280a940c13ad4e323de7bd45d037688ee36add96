let host;
let guest, guest2;
let property, property2, property3, property4;
let booking, booking2, booking3, booking4;
let cancelledBooking, cancelledBooking1, finishedBooking;
let review;
let payment, payment2, payment3;
describe('users', () => {
  describe('post users', () => {
    test('success host', async () => {
      const r = await fetch('http://localhost:8080/users', {
        method: 'POST',
        body: JSON.stringify({
          "email": "host@exaMple.com",
          "fullName": "Ana Host",
          "phone": "+1-555-1000",
          "roles": [
            "host"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      host = await r.json()
      expect(r.status).toBe(201)
      expect(host).toEqual({
        "email": "host@example.com",
        "fullName": "Ana Host",
        "phone": "+1-555-1000",
        "roles": [
          "host"
        ],
        "id": expect.any(String),
        "createdAt": expect.any(String),
        "updatedAt": expect.any(String)
      })
    })
    test('success guest', async () => {
      const r = await fetch('http://localhost:8080/users', {
        method: 'POST',
        body: JSON.stringify({
          "email": "guest@exaMple.com",
          "fullName": "Ana Guest",
          "phone": "+1-555-1000",
          "roles": [
            "guest"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      guest = await r.json()
      expect(r.status).toBe(201)
    })
    test('failure', async () => {
      const r = await fetch('http://localhost:8080/users', {
        method: 'POST',
        body: JSON.stringify({
          "email": "host@exaMple.com",
          "fullName": "Ana Host",
          "phone": "+1-555-1000",
          "roles": [
            "host"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      expect(r.status).toBe(409) // email уже используется
    })
  })
  describe('get user', () => {
    test('success', async () => {
      const r = await fetch(`http://localhost:8080/users/${host.id}`)
      expect(r.status).toBe(200)
    })
    test('failure: wrong uuid', async () => {
      const r = await fetch('http://localhost:8080/users/123')
      expect(r.status).toBe(400)
    })
    test('failure: user not found', async () => {
      const r = await fetch('http://localhost:8080/users/33333333-3333-4562-b3fc-2c963f66afa6')
      expect(r.status).toBe(404)
    })
  })
  describe('get users', () => {
    test('success', async () => {
      const r = await fetch('http://localhost:8080/users')
      expect(r.status).toBe(200)
    })
    test('role filter', async () => {
      const r = await fetch('http://localhost:8080/users?role=host')
      const { data: users } = await r.json()
      expect(r.status).toBe(200)
      expect(users.every(u => u.roles.includes('host'))).toBe(true)
    })
    test('limit', async () => {
      const r = await fetch('http://localhost:8080/users?limit=1')
      const { data: users } = await r.json()
      expect(r.status).toBe(200)
      expect(users.length).toBe(1)
    })
    test('offset', async () => {
      const r1 = await fetch('http://localhost:8080/users?limit=2')
      const { data: users1 } = await r1.json()
      const r2 = await fetch('http://localhost:8080/users?limit=1&offset=1')
      const { data: users2 } = await r2.json()
      expect(users2[0].id).toBe(users1[1].id)
    })
    test('wrong role', async () => {
      const r = await fetch('http://localhost:8080/users?role=wrong')
      expect(r.status).toBe(400)
    })
    test('wrong limit', async () => {
      const r = await fetch('http://localhost:8080/users?limit=0')
      expect(r.status).toBe(400)
    })
    test('wrong offset', async () => {
      const r = await fetch('http://localhost:8080/users?offset=-1')
      expect(r.status).toBe(400)
    })
  })
})

describe('properties', () => {
  describe('post properties', () => {
    test('success', async () => {
      const r = await fetch('http://localhost:8080/properties', {
        method: 'POST',
        body: JSON.stringify({
          "hostId": host.id,
          "title": "Cozy Loft",
          "description": "Loft in city center with balcony",
          "type": "apartment",
          "capacity": 3,
          "basePrice": 120,
          "currency": "USD",
          "address": {
            "line1": "Main str. 1",
            "city": "Berlin",
            "country": "DE",
            "latitude": 52.52,
            "longitude": 13.405
          },
          "amenities": [
            "wifi",
            "kitchen",
            "heating"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      property = await r.json()
      expect(r.status).toBe(201)
      expect(property).toEqual({
        "hostId": host.id,
        "title": "Cozy Loft",
        "description": "Loft in city center with balcony",
        "type": "apartment",
        "capacity": 3,
        "basePrice": "120.00",
        "currency": "USD",
        "address": {
          "line1": "Main str. 1",
          line2: null,
          "city": "Berlin",
          "country": "DE",
          "latitude": 52.52,
          "longitude": 13.405
        },
        "amenities": [
          "wifi",
          "kitchen",
          "heating"
        ],
        avgRating: null,
        cleaningFee: null,
        maxGuests: null,
        reviewCount: 0,
        createdAt: expect.any(String),
        updatedAt: expect.any(String),
        id: expect.any(String)
      })
    })
    test('wrong host', async () => {
      const r1 = await fetch('http://localhost:8080/properties', {
        method: 'POST',
        body: JSON.stringify({
          "hostId": "wrong",
          "title": "Cozy Loft",
          "description": "Loft in city center with balcony",
          "type": "apartment",
          "capacity": 3,
          "basePrice": 120,
          "currency": "USD",
          "address": {
            "line1": "Main str. 1",
            "city": "Berlin",
            "country": "DE",
            "latitude": 52.52,
            "longitude": 13.405
          },
          "amenities": [
            "wifi",
            "kitchen",
            "heating"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      const r2 = await fetch('http://localhost:8080/properties', {
        method: 'POST',
        body: JSON.stringify({
          "hostId": "33333333-3333-4562-b3fc-2c963f66afa6",
          "title": "Cozy Loft",
          "description": "Loft in city center with balcony",
          "type": "apartment",
          "capacity": 3,
          "basePrice": 120,
          "currency": "USD",
          "address": {
            "line1": "Main str. 1",
            "city": "Berlin",
            "country": "DE",
            "latitude": 52.52,
            "longitude": 13.405
          },
          "amenities": [
            "wifi",
            "kitchen",
            "heating"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      expect(r1.status).toBe(400) // not an uuid
      expect(r2.status).toBe(404) // not found
    })
  })
  describe('get property', () => {
    test('success', async () => {
      const r = await fetch(`http://localhost:8080/properties/${property.id}`)
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual(property)
    })
    test('not found', async () => {
      const r1 = await fetch('http://localhost:8080/properties/wrong')
      const r2 = await fetch('http://localhost:8080/properties/33333333-3333-4562-b3fc-2c963f66afa6')
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(404)
    })
  })
  describe('get properties', () => {
    beforeAll(async () => {
      const r2 = await fetch('http://localhost:8080/properties', {
        method: 'POST',
        body: JSON.stringify({
          "hostId": host.id,
          "title": "Luxury Villa",
          "description": "Villa with pool",
          "type": "villa",
          "capacity": 6,
          "basePrice": 350,
          "currency": "USD",
          "address": {
            "line1": "Beach Road 5",
            "city": "Miami",
            "country": "US",
            "latitude": 25.76,
            "longitude": -80.19
          },
          "amenities": [
            "wifi",
            "pool",
            "parking"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      property2 = await r2.json()

      const r3 = await fetch('http://localhost:8080/properties', {
        method: 'POST',
        body: JSON.stringify({
          "hostId": host.id,
          "title": "Studio Apartment",
          "description": "Small studio",
          "type": "studio",
          "capacity": 2,
          "basePrice": 80,
          "currency": "USD",
          "address": {
            "line1": "Park Ave 10",
            "city": "Berlin",
            "country": "DE",
            "latitude": 52.51,
            "longitude": 13.40
          },
          "amenities": [
            "wifi",
            "heating"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      property3 = await r3.json()

      const r4 = await fetch('http://localhost:8080/properties', {
        method: 'POST',
        body: JSON.stringify({
          "hostId": host.id,
          "title": "Modern House",
          "description": "House with garden",
          "type": "house",
          "capacity": 5,
          "basePrice": 200,
          "currency": "USD",
          "address": {
            "line1": "Green Street 20",
            "city": "Miami",
            "country": "US",
            "latitude": 25.77,
            "longitude": -80.20
          },
          "amenities": [
            "wifi",
            "kitchen",
            "parking",
            "garden"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      property4 = await r4.json()
    })

    test('success', async () => {
      const r = await fetch('http://localhost:8080/properties')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.length).toBeGreaterThanOrEqual(4)
    })

    test('host_id filter', async () => {
      const r = await fetch(`http://localhost:8080/properties?host_id=${host.id}`)
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => p.hostId === host.id)).toBe(true)
      expect(properties.length).toBeGreaterThanOrEqual(4)
    })

    test('host_id filter: invalid uuid', async () => {
      const r = await fetch('http://localhost:8080/properties?host_id=invalid')
      expect(r.status).toBe(400)
    })

    test('city filter', async () => {
      const r = await fetch('http://localhost:8080/properties?city=Berlin')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => p.address.city === 'Berlin')).toBe(true)
      expect(properties.length).toBe(2) // property и property3
    })

    test('type filter', async () => {
      const r = await fetch('http://localhost:8080/properties?type=villa')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => p.type === 'villa')).toBe(true)
      expect(properties.length).toBe(1)
    })

    test('type filter: invalid type', async () => {
      const r = await fetch('http://localhost:8080/properties?type=invalid')
      expect(r.status).toBe(400)
    })

    test('min_price filter', async () => {
      const r = await fetch('http://localhost:8080/properties?min_price=150')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => parseFloat(p.basePrice) >= 150)).toBe(true)
    })

    test('min_price filter: invalid value', async () => {
      const r = await fetch('http://localhost:8080/properties?min_price=-10')
      expect(r.status).toBe(400)
    })

    test('max_price filter', async () => {
      const r = await fetch('http://localhost:8080/properties?max_price=150')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => parseFloat(p.basePrice) <= 150)).toBe(true)
    })

    test('max_price filter: invalid value', async () => {
      const r = await fetch('http://localhost:8080/properties?max_price=-10')
      expect(r.status).toBe(400)
    })

    test('min_price and max_price filter', async () => {
      const r = await fetch('http://localhost:8080/properties?min_price=100&max_price=250')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => {
        const price = parseFloat(p.basePrice)
        return price >= 100 && price <= 250
      })).toBe(true)
    })

    test('amenities filter: single amenity', async () => {
      const r = await fetch('http://localhost:8080/properties?amenities=pool')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p => p.amenities.includes('pool'))).toBe(true)
    })

    test('amenities filter: multiple amenities', async () => {
      const r = await fetch('http://localhost:8080/properties?amenities=wifi,kitchen')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p =>
        p.amenities.includes('wifi') && p.amenities.includes('kitchen')
      )).toBe(true)
    })

    test('combined filters', async () => {
      const r = await fetch('http://localhost:8080/properties?city=Miami&type=house&min_price=150')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.every(p =>
        p.address.city === 'Miami' &&
        p.type === 'house' &&
        parseFloat(p.basePrice) >= 150
      )).toBe(true)
    })

    test('sort: price_asc', async () => {
      const r = await fetch('http://localhost:8080/properties?sort=price_asc')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      for (let i = 1; i < properties.length; i++) {
        expect(parseFloat(properties[i].basePrice)).toBeGreaterThanOrEqual(
          parseFloat(properties[i - 1].basePrice)
        )
      }
    })

    test('sort: price_desc', async () => {
      const r = await fetch('http://localhost:8080/properties?sort=price_desc')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      for (let i = 1; i < properties.length; i++) {
        expect(parseFloat(properties[i].basePrice)).toBeLessThanOrEqual(
          parseFloat(properties[i - 1].basePrice)
        )
      }
    })

    test('sort: rating_desc', async () => {
      const r = await fetch('http://localhost:8080/properties?sort=rating_desc')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      // TODO: actually check
      expect(properties).toBeDefined()
    })

    test('sort: rating_asc', async () => {
      const r = await fetch('http://localhost:8080/properties?sort=rating_asc')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties).toBeDefined()
    })

    test('sort: created_desc (default)', async () => {
      const r = await fetch('http://localhost:8080/properties?sort=created_desc')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      for (let i = 1; i < properties.length; i++) {
        expect(new Date(properties[i].createdAt).getTime()).toBeLessThanOrEqual(
          new Date(properties[i - 1].createdAt).getTime()
        )
      }
    })

    test('sort: invalid value', async () => {
      const r = await fetch('http://localhost:8080/properties?sort=invalid')
      expect(r.status).toBe(400)
    })

    test('limit', async () => {
      const r = await fetch('http://localhost:8080/properties?limit=2')
      const { data: properties } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.length).toBe(2)
    })

    test('offset', async () => {
      const r1 = await fetch('http://localhost:8080/properties?limit=3')
      const { data: properties1 } = await r1.json()
      const r2 = await fetch('http://localhost:8080/properties?limit=2&offset=1')
      const { data: properties2 } = await r2.json()
      expect(properties2[0].id).toBe(properties1[1].id)
      expect(properties2[1].id).toBe(properties1[2].id)
    })

    test('limit and offset with filters', async () => {
      const r = await fetch('http://localhost:8080/properties?city=Berlin&limit=1&offset=0')
      const { data: properties, meta } = await r.json()
      expect(r.status).toBe(200)
      expect(properties.length).toBe(1)
      expect(meta.total).toBe(2)
      expect(meta.limit).toBe(1)
      expect(meta.offset).toBe(0)
    })
  })
})

describe('bookings', () => {
  describe('post bookings', () => {
    test('success', async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2025-05-01",
          "checkOut": "2025-05-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      booking = await r.json()
      expect(r.status).toBe(201)
      expect(booking).toEqual({
        id: expect.any(String),
        propertyId: property.id,
        guestId: guest.id,
        checkIn: '2025-05-01',
        checkOut: '2025-05-05',
        totalPrice: 480,
        currency: 'USD',
        status: 'pending',
        createdAt: expect.any(String),
        updatedAt: expect.any(String),
      })
    })
    test('conflict dates', async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2025-05-01",
          "checkOut": "2025-05-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(409)
    })
    test('not found property', async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": '33333333-3333-4562-b3fc-2c963f66afa6',
          "guestId": guest.id,
          "checkIn": "2025-05-01",
          "checkOut": "2025-05-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(404)
    })
    test('not found guest', async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": '33333333-3333-4562-b3fc-2c963f66afa6',
          "checkIn": "2025-05-01",
          "checkOut": "2025-05-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(404)
    })
    test('invalid currency', async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2025-05-01",
          "checkOut": "2025-05-05",
          "totalPrice": 480,
          "currency": "UD"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('invalid price', async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2025-05-01",
          "checkOut": "2025-05-05",
          "totalPrice": -480,
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('invalid dates', async () => {
      const r1 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "20250501",
          "checkOut": "2025-05-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      const r2 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2025-05-01",
          "checkOut": "20250505",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
    })
  })
  describe('get booking', () => {
    test('success', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + booking.id)
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual(booking)
    })
    test('not found', async () => {
      const r = await fetch('http://localhost:8080/bookings/33333333-3333-4562-b3fc-2c963f66afa6')
      expect(r.status).toBe(404)
    })
    test('invalid id', async () => {
      const r = await fetch('http://localhost:8080/bookings/wrong')
      expect(r.status).toBe(400)
    })
  })
  describe('get bookings', () => {
    beforeAll(async () => {
      const r2 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property2.id,
          "guestId": guest.id,
          "checkIn": "2025-06-01",
          "checkOut": "2025-06-05",
          "totalPrice": 1400,
          "currency": "USD",
          "status": "confirmed"
        }),
      })
      booking2 = await r2.json()

      const r3 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property3.id,
          "guestId": guest.id,
          "checkIn": "2025-07-01",
          "checkOut": "2025-07-03",
          "totalPrice": 160,
          "currency": "USD",
          "status": "cancelled"
        }),
      })
      booking3 = await r3.json()

      const r4 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property4.id,
          "guestId": guest.id,
          "checkIn": "2025-08-01",
          "checkOut": "2025-08-10",
          "totalPrice": 1800,
          "currency": "USD",
          "status": "finished"
        }),
      })
      booking4 = await r4.json()
    })

    test('success', async () => {
      const r = await fetch('http://localhost:8080/bookings')
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.length).toBeGreaterThanOrEqual(4)
    })

    test('user_id filter with guest role', async () => {
      const r = await fetch(`http://localhost:8080/bookings?user_id=${guest.id}&role=guest`)
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b => b.guestId === guest.id)).toBe(true)
      expect(bookings.length).toBeGreaterThanOrEqual(4)
    })

    test('user_id filter with host role', async () => {
      const r = await fetch(`http://localhost:8080/bookings?user_id=${host.id}&role=host`)
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      const hostPropertyIds = [property.id, property2.id, property3.id, property4.id]
      expect(bookings.every(b => hostPropertyIds.includes(b.propertyId))).toBe(true)
      expect(bookings.length).toBeGreaterThanOrEqual(4)
    })

    test('user_id filter: invalid uuid', async () => {
      const r = await fetch('http://localhost:8080/bookings?user_id=invalid')
      expect(r.status).toBe(400)
    })

    test('role filter: invalid role', async () => {
      const r = await fetch('http://localhost:8080/bookings?role=admin')
      expect(r.status).toBe(400)
    })

    test('property_id filter', async () => {
      const r = await fetch(`http://localhost:8080/bookings?property_id=${property.id}`)
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b => b.propertyId === property.id)).toBe(true)
      expect(bookings.length).toBe(1)
    })

    test('property_id filter: invalid uuid', async () => {
      const r = await fetch('http://localhost:8080/bookings?property_id=invalid')
      expect(r.status).toBe(400)
    })

    test('status filter: pending', async () => {
      const r = await fetch('http://localhost:8080/bookings?status=pending')
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b => b.status === 'pending')).toBe(true)
    })

    test('status filter: confirmed', async () => {
      const r = await fetch('http://localhost:8080/bookings?status=confirmed')
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b => b.status === 'confirmed')).toBe(true)
      expect(bookings.length).toBeGreaterThanOrEqual(1)
    })

    test('status filter: cancelled', async () => {
      const r = await fetch('http://localhost:8080/bookings?status=cancelled')
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b => b.status === 'cancelled')).toBe(true)
      expect(bookings.length).toBeGreaterThanOrEqual(1)
    })

    test('status filter: finished', async () => {
      const r = await fetch('http://localhost:8080/bookings?status=finished')
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b => b.status === 'finished')).toBe(true)
      expect(bookings.length).toBeGreaterThanOrEqual(1)
    })

    test('status filter: invalid status', async () => {
      const r = await fetch('http://localhost:8080/bookings?status=invalid')
      expect(r.status).toBe(400)
    })

    test('combined filters: property_id and status', async () => {
      const r = await fetch(`http://localhost:8080/bookings?property_id=${property2.id}&status=confirmed`)
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b =>
        b.propertyId === property2.id && b.status === 'confirmed'
      )).toBe(true)
    })

    test('combined filters: user_id, role and status', async () => {
      const r = await fetch(`http://localhost:8080/bookings?user_id=${guest.id}&role=guest&status=pending`)
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.every(b =>
        b.guestId === guest.id && b.status === 'pending'
      )).toBe(true)
    })

    test('limit', async () => {
      const r = await fetch('http://localhost:8080/bookings?limit=2')
      const { data: bookings } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.length).toBe(2)
    })

    test('limit: invalid value', async () => {
      const r1 = await fetch('http://localhost:8080/bookings?limit=0')
      const r2 = await fetch('http://localhost:8080/bookings?limit=101')
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
    })

    test('offset', async () => {
      const r1 = await fetch('http://localhost:8080/bookings?limit=3')
      const { data: bookings1 } = await r1.json()
      const r2 = await fetch('http://localhost:8080/bookings?limit=2&offset=1')
      const { data: bookings2 } = await r2.json()
      expect(bookings2[0].id).toBe(bookings1[1].id)
      expect(bookings2[1].id).toBe(bookings1[2].id)
    })

    test('offset: invalid value', async () => {
      const r = await fetch('http://localhost:8080/bookings?offset=-1')
      expect(r.status).toBe(400)
    })

    test('limit and offset with filters', async () => {
      const r = await fetch(`http://localhost:8080/bookings?user_id=${guest.id}&role=guest&limit=2&offset=0`)
      const { data: bookings, meta } = await r.json()
      expect(r.status).toBe(200)
      expect(bookings.length).toBe(2)
      expect(meta.total).toBeGreaterThanOrEqual(4)
      expect(meta.limit).toBe(2)
      expect(meta.offset).toBe(0)
    })
  })
  describe('patch bookings', () => {
    beforeAll(async () => {
      const r = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2024-05-01",
          "checkOut": "2024-05-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      cancelledBooking = await r.json()
      const r1 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2024-04-01",
          "checkOut": "2024-04-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      finishedBooking = await r1.json()
      const r2 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2024-03-01",
          "checkOut": "2024-03-05",
          "totalPrice": 480,
          "currency": "USD"
        }),
      })
      cancelledBooking1 = await r2.json()
    })
    test('invalid transition: pending to finished', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'finished',
        }),
      })
      expect(r.status).toBe(409)
    })
    test('success: pending to confirmed', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'confirmed',
        }),
      })
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual({
        ...cancelledBooking,
        updatedAt: expect.any(String),
        status: 'confirmed',
      })
    })
    test('invalid transition: confirmed to pending', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'pending',
        }),
      })
      expect(r.status).toBe(409)
    })
    test('success: confirmed to cancelled', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'cancelled',
        }),
      })
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual({
        ...cancelledBooking,
        updatedAt: expect.any(String),
        status: 'cancelled',
      })
    })
    test('invalid transition: cancelled to any', async () => {
      const r1 = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'finished',
        }),
      })
      const r2 = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'pending',
        }),
      })
      const r3 = await fetch('http://localhost:8080/bookings/' + cancelledBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'confirmed',
        }),
      })
      expect(r1.status).toBe(409)
      expect(r2.status).toBe(409)
      expect(r3.status).toBe(409)
    })
    test('success: confirmed to finished', async () => {
      await fetch('http://localhost:8080/bookings/' + finishedBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'confirmed',
        }),
      })
      
      const r = await fetch('http://localhost:8080/bookings/' + finishedBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'finished',
        }),
      })
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual({
        ...finishedBooking,
        updatedAt: expect.any(String),
        status: 'finished',
      })
    })
    test('invalid transition: finished to any', async () => {
      const r1 = await fetch('http://localhost:8080/bookings/' + finishedBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'cancelled',
        }),
      })
      const r2 = await fetch('http://localhost:8080/bookings/' + finishedBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'pending',
        }),
      })
      const r3 = await fetch('http://localhost:8080/bookings/' + finishedBooking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'confirmed',
        }),
      })
      expect(r1.status).toBe(409)
      expect(r2.status).toBe(409)
      expect(r3.status).toBe(409)
    })
    test('success: pending to cancelled', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + cancelledBooking1.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'cancelled',
        }),
      })
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual({
        ...cancelledBooking1,
        updatedAt: expect.any(String),
        status: 'cancelled',
      })
    })
    test('invalid status', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + booking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'invalid',
        }),
      })
    })
    test('no status passed', async () => {
      const r = await fetch('http://localhost:8080/bookings/' + booking.id, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
        }),
      })
    })
    test('not found id', async () => {
      const r = await fetch('http://localhost:8080/bookings/33333333-3333-4562-b3fc-2c963f66afa6', {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'confirmed',
        }),
      })
      expect(r.status).toBe(404)
    })
    test('invalid id', async () => {
      const r = await fetch('http://localhost:8080/bookings/invalid', {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'confirmed',
        }),
      })
      expect(r.status).toBe(400)
    })
  })
})

describe('reviews', () => {
  describe('post reviews', () => {
    beforeAll(async () => {
      const r = await fetch('http://localhost:8080/users', {
        method: 'POST',
        body: JSON.stringify({
          "email": "guest@another.com",
          "fullName": "Ana Guest",
          "phone": "+1-555-1000",
          "roles": [
            "guest"
          ]
        }),
        headers: {
          'Content-Type': 'application/json',
        },
      })
      guest2 = await r.json()
    })
    test('success', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "bookingId": finishedBooking.id,
          "guestId": guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      review = await r.json()
      expect(r.status).toBe(201)
      expect(review).toEqual({
        id: expect.any(String),
        propertyId: property.id,
        bookingId: finishedBooking.id,
        guestId: guest.id,
        rating: 5,
        comment: "Great stay, friendly host!",
        createdAt: expect.any(String),
      })
    })
    test('duplicate review', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "bookingId": finishedBooking.id,
          "guestId": guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(409)
    })
    test('invalid propertyId', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": "wrong",
        bookingId: finishedBooking.id,
        guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('invalid bookingId', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: "wrong",
          guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('invalid guestId', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: "wrong",
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('invalid rating', async () => {
      const r1 = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: guest.id,
          "rating": 0,
          "comment": "Great stay, friendly host!"
        }),
      })
      const r2 = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: guest.id,
          "rating": 10,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
    })
    test('invalid comment', async () => {
      const r1 = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: guest.id,
          "rating": 5,
          "comment": 123
        }),
      })
      const r2 = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: guest.id,
          "rating": 10,
          "comment": "Great stay, friendly host!".repeat(100)
        }),
      })
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
    })
    test('not found property', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": "33333333-3333-4562-b3fc-2c963f66afa6",
          bookingId: finishedBooking.id,
          guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(404)
    })
    test('not found booking', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: "33333333-3333-4562-b3fc-2c963f66afa6",
          guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(404)
    })
    test('not found guest', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: "33333333-3333-4562-b3fc-2c963f66afa6",
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(404)
    })
    test('booking unrelated to property', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property2.id,
          bookingId: finishedBooking.id,
          guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('booking unrelated to guest', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: finishedBooking.id,
          guestId: guest2.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('cancelled booking', async () => {
      const r = await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: cancelledBooking.id,
          guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      expect(r.status).toBe(409)
    })
  })
  describe('get reviews', () => {
    test('success', async () => {
      const r = await fetch('http://localhost:8080/reviews')
      const { data: reviews } = await r.json()
      expect(r.status).toBe(200)
      expect(Array.isArray(reviews)).toBe(true)
      expect(reviews.length).toBeGreaterThanOrEqual(1)
      expect(reviews[0]).toEqual(review)
    })
    test('propertyId filter', async () => {
      const r = await fetch(`http://localhost:8080/reviews?property_id=${property.id}`)
      const { data: reviews } = await r.json()
      expect(r.status).toBe(200)
      expect(reviews.length).toBeGreaterThanOrEqual(1)
      expect(reviews.every(review => review.propertyId === property.id)).toBe(true)
    })
    test('guestId filter', async () => {
      const r = await fetch(`http://localhost:8080/reviews?guest_id=${guest.id}`)
      const { data: reviews } = await r.json()
      expect(r.status).toBe(200)
      expect(reviews.length).toBeGreaterThanOrEqual(1)
      expect(reviews.every(review => review.guestId === guest.id)).toBe(true)
    })
    test('limit', async () => {
      const r = await fetch('http://localhost:8080/reviews?limit=1')
      const { data: reviews } = await r.json()
      expect(r.status).toBe(200)
      expect(reviews.length).toBe(1)
    })
    test('offset', async () => {
      const r = await fetch('http://localhost:8080/reviews?offset=0&limit=2')
      const { data: [_, checkedReview] } = await r.json()
      
      const r1 = await fetch('http://localhost:8080/reviews?offset=1')
      const { data: reviews } = await r1.json()
      expect(r.status).toBe(200)
      expect(reviews[0]).toEqual(checkedReview)
    })
    test('invalid propertyId', async () => {
      const r = await fetch('http://localhost:8080/reviews?property_id=invalid')
      expect(r.status).toBe(400)
    })
    test('invalid guestId', async () => {
      const r = await fetch('http://localhost:8080/reviews?guest_id=invalid')
      expect(r.status).toBe(400)
    })
    test('invalid limit', async () => {
      const r = await fetch('http://localhost:8080/reviews?limit=0')
      const r1 = await fetch('http://localhost:8080/reviews?limit=1000')
      const r2 = await fetch('http://localhost:8080/reviews?limit=a')
      expect(r.status).toBe(400)
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
    })
    test('invalid offset', async () => {
      const r = await fetch('http://localhost:8080/reviews?offset=-10')
      const r1 = await fetch('http://localhost:8080/reviews?limit=a')
      expect(r.status).toBe(400)
      expect(r1.status).toBe(400)
    })
  })
  describe('property rating changes with reviews', () => {
    test('1 review', async () => {
      const r = await fetch('http://localhost:8080/properties/' + property.id)
      const { avgRating } = await r.json()
      expect(avgRating).toBe('5.00')
    })
    test('2 reviews', async () => {
      const r0 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2023-05-01",
          "checkOut": "2023-05-05",
          "totalPrice": 480,
          "currency": "USD",
          status: 'finished',
        }),
      })
      const newBooking = await r0.json()

      await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: newBooking.id,
          guestId: guest.id,
          "rating": 4,
          "comment": "Great stay, friendly host!"
        }),
      })
      
      const r = await fetch('http://localhost:8080/properties/' + property.id)
      const { avgRating } = await r.json()
      expect(avgRating).toBe('4.50')
    })
    test('3 reviews', async () => {
      const r0 = await fetch('http://localhost:8080/bookings', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          "guestId": guest.id,
          "checkIn": "2022-05-01",
          "checkOut": "2022-05-05",
          "totalPrice": 480,
          "currency": "USD",
          status: 'finished',
        }),
      })
      const newBooking = await r0.json()
      
      await fetch('http://localhost:8080/reviews', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "propertyId": property.id,
          bookingId: newBooking.id,
          guestId: guest.id,
          "rating": 5,
          "comment": "Great stay, friendly host!"
        }),
      })
      
      const r = await fetch('http://localhost:8080/properties/' + property.id)
      const { avgRating } = await r.json()
      expect(avgRating).toBe('4.67')
    })
  })
})

describe('payments', () => {
  describe('post payments', () => {
    test('success', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking.id,
          "amount": 480,
          "currency": "USD",
          "method": "card"
        }),
      })
      payment = await r.json()
      expect(r.status).toBe(201)
      expect(payment).toEqual({
        id: expect.any(String),
        bookingId: booking.id,
        amount: 480,
        currency: 'USD',
        method: 'card',
        status: 'pending',
        createdAt: expect.any(String),
        updatedAt: expect.any(String),
      })
    })
    test('success without method', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking2.id,
          "amount": 1400,
          "currency": "USD"
        }),
      })
      payment2 = await r.json()
      expect(r.status).toBe(201)
      expect(payment2).toEqual({
        id: expect.any(String),
        bookingId: booking2.id,
        amount: 1400,
        currency: 'USD',
        status: 'pending',
        createdAt: expect.any(String),
        updatedAt: expect.any(String),
      })
    })
    test('duplicate payment', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking.id,
          "amount": 480,
          "currency": "USD",
          "method": "card"
        }),
      })
      expect(r.status).toBe(409)
    })
    test('not found booking', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": "33333333-3333-4562-b3fc-2c963f66afa6",
          "amount": 480,
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(404)
    })
    test('invalid bookingId', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": "wrong",
          "amount": 480,
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('invalid amount', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking3.id,
          "amount": -100,
          "currency": "USD"
        }),
      })
      const r1 = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking3.id,
          "amount": "abc",
          "currency": "USD"
        }),
      })
      expect(r.status).toBe(400)
      expect(r1.status).toBe(400)
    })
    test('invalid currency', async () => {
      const r = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking3.id,
          "amount": 100,
          "currency": "US"
        }),
      })
      expect(r.status).toBe(400)
    })
    test('missing required fields', async () => {
      const r1 = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "amount": 100,
          "currency": "USD"
        }),
      })
      const r2 = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking3.id,
          "currency": "USD"
        }),
      })
      const r3 = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking3.id,
          "amount": 100
        }),
      })
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
      expect(r3.status).toBe(400)
    })
  })
  describe('get payment', () => {
    test('success', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment.id}`)
      expect(r.status).toBe(200)
      expect(await r.json()).toEqual(payment)
    })
    test('not found', async () => {
      const r = await fetch('http://localhost:8080/payments/33333333-3333-4562-b3fc-2c963f66afa6')
      expect(r.status).toBe(404)
    })
    test('invalid id', async () => {
      const r = await fetch('http://localhost:8080/payments/wrong')
      expect(r.status).toBe(400)
    })
  })
  describe('get payments', () => {
    beforeAll(async () => {
      const r3 = await fetch('http://localhost:8080/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          "bookingId": booking3.id,
          "amount": 160,
          "currency": "USD",
          "method": "paypal"
        }),
      })
      payment3 = await r3.json()
    })
    test('success', async () => {
      const r = await fetch('http://localhost:8080/payments')
      const { data: payments } = await r.json()
      expect(r.status).toBe(200)
      expect(payments.length).toBeGreaterThanOrEqual(3)
    })
    test('booking_id filter', async () => {
      const r = await fetch(`http://localhost:8080/payments?booking_id=${booking.id}`)
      const { data: payments } = await r.json()
      expect(r.status).toBe(200)
      expect(payments.every(p => p.bookingId === booking.id)).toBe(true)
      expect(payments.length).toBe(1)
    })
    test('booking_id filter: invalid uuid', async () => {
      const r = await fetch('http://localhost:8080/payments?booking_id=invalid')
      expect(r.status).toBe(400)
    })
    test('status filter: pending', async () => {
      const r = await fetch('http://localhost:8080/payments?status=pending')
      const { data: payments } = await r.json()
      expect(r.status).toBe(200)
      expect(payments.every(p => p.status === 'pending')).toBe(true)
    })
    test('status filter: invalid status', async () => {
      const r = await fetch('http://localhost:8080/payments?status=invalid')
      expect(r.status).toBe(400)
    })
    test('combined filters: booking_id and status', async () => {
      const r = await fetch(`http://localhost:8080/payments?booking_id=${booking.id}&status=pending`)
      const { data: payments } = await r.json()
      expect(r.status).toBe(200)
      expect(payments.every(p =>
        p.bookingId === booking.id && p.status === 'pending'
      )).toBe(true)
    })
    test('limit', async () => {
      const r = await fetch('http://localhost:8080/payments?limit=2')
      const { data: payments } = await r.json()
      expect(r.status).toBe(200)
      expect(payments.length).toBe(2)
    })
    test('limit: invalid value', async () => {
      const r1 = await fetch('http://localhost:8080/payments?limit=0')
      const r2 = await fetch('http://localhost:8080/payments?limit=101')
      const r3 = await fetch('http://localhost:8080/payments?limit=a')
      expect(r1.status).toBe(400)
      expect(r2.status).toBe(400)
      expect(r3.status).toBe(400)
    })
    test('offset', async () => {
      const r1 = await fetch('http://localhost:8080/payments?limit=3')
      const { data: payments1 } = await r1.json()
      const r2 = await fetch('http://localhost:8080/payments?limit=2&offset=1')
      const { data: payments2 } = await r2.json()
      expect(payments2[0].id).toBe(payments1[1].id)
      expect(payments2[1].id).toBe(payments1[2].id)
    })
    test('offset: invalid value', async () => {
      const r = await fetch('http://localhost:8080/payments?offset=-1')
      const r1 = await fetch('http://localhost:8080/payments?offset=a')
      expect(r.status).toBe(400)
      expect(r1.status).toBe(400)
    })
    test('limit and offset with filters', async () => {
      const r = await fetch('http://localhost:8080/payments?status=pending&limit=2&offset=0')
      const { data: payments, meta } = await r.json()
      expect(r.status).toBe(200)
      expect(payments.length).toBe(2)
      expect(payments.every(p => p.status === 'pending')).toBe(true)
      expect(meta.limit).toBe(2)
      expect(meta.offset).toBe(0)
    })
  })
  describe('patch payments', () => {
    test('success: pending to authorized', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment.id}`, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'authorized',
        }),
      })
      expect(r.status).toBe(200)
      const updated = await r.json()
      expect(updated).toEqual({
        ...payment,
        updatedAt: expect.any(String),
        status: 'authorized',
      })
    })
    test('success: authorized to captured', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment.id}`, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'captured',
        }),
      })
      expect(r.status).toBe(200)
      const updated = await r.json()
      expect(updated.status).toBe('captured')
      expect(updated.processedAt).toBeDefined()
    })
    test('success: pending to failed', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment2.id}`, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'failed',
        }),
      })
      expect(r.status).toBe(200)
      const updated = await r.json()
      expect(updated.status).toBe('failed')
      expect(updated.processedAt).toBeDefined()
    })
    test('success: pending to refunded', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment3.id}`, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'refunded',
        }),
      })
      expect(r.status).toBe(200)
      const updated = await r.json()
      expect(updated.status).toBe('refunded')
      expect(updated.processedAt).toBeDefined()
    })
    test('invalid status', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment.id}`, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'invalid',
        }),
      })
      expect(r.status).toBe(400)
    })
    test('no status passed', async () => {
      const r = await fetch(`http://localhost:8080/payments/${payment.id}`, {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({}),
      })
      expect(r.status).toBe(400)
    })
    test('not found id', async () => {
      const r = await fetch('http://localhost:8080/payments/33333333-3333-4562-b3fc-2c963f66afa6', {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'captured',
        }),
      })
      expect(r.status).toBe(404)
    })
    test('invalid id', async () => {
      const r = await fetch('http://localhost:8080/payments/invalid', {
        method: 'PATCH',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          status: 'captured',
        }),
      })
      expect(r.status).toBe(400)
    })
  })
})

describe('search properties', () => {
  test('success: basic search', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThan(0)
    expect(properties.every(p => p.address.city === 'Berlin')).toBe(true)
    expect(properties.every(p => p.isAvailable === true)).toBe(true)
  })
  test('missing required param: city', async () => {
    const r = await fetch('http://localhost:8080/properties/search?check_in=2026-06-01&check_out=2026-06-05')
    expect(r.status).toBe(400)
  })
  test('missing required param: check_in', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_out=2026-06-05')
    expect(r.status).toBe(400)
  })
  test('missing required param: check_out', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01')
    expect(r.status).toBe(400)
  })
  test('missing all required params', async () => {
    const r = await fetch('http://localhost:8080/properties/search')
    expect(r.status).toBe(400)
  })
  test('invalid date format: check_in', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=20260601&check_out=2026-06-05')
    expect(r.status).toBe(400)
  })
  test('invalid date format: check_out', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=20260605')
    expect(r.status).toBe(400)
  })
  test('invalid date format: non-date string', async () => {
    const r1 = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=invalid&check_out=2026-06-05')
    const r2 = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=invalid')
    expect(r1.status).toBe(400)
    expect(r2.status).toBe(400)
  })
  test('invalid date range: check_out before check_in', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-05&check_out=2026-06-01')
    expect(r.status).toBe(400)
  })
  test('invalid date range: check_out equals check_in', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-01')
    expect(r.status).toBe(400)
  })
  test('guests filter', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=3')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => p.capacity >= 3)).toBe(true)
  })
  test('guests filter: invalid value (zero)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=0')
    expect(r.status).toBe(400)
  })
  test('guests filter: invalid value (negative)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=-1')
    expect(r.status).toBe(400)
  })
  test('guests filter: invalid value (non-numeric)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=abc')
    expect(r.status).toBe(400)
  })
  test('min_price filter', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&min_price=100')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => parseFloat(p.basePrice) >= 100)).toBe(true)
  })
  test('min_price filter: invalid value (negative)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&min_price=-10')
    expect(r.status).toBe(400)
  })
  test('min_price filter: invalid value (non-numeric)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&min_price=abc')
    expect(r.status).toBe(400)
  })
  test('max_price filter', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&max_price=150')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => parseFloat(p.basePrice) <= 150)).toBe(true)
  })
  test('max_price filter: invalid value (negative)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&max_price=-10')
    expect(r.status).toBe(400)
  })
  test('max_price filter: invalid value (non-numeric)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&max_price=abc')
    expect(r.status).toBe(400)
  })
  test('min_price and max_price filter', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&min_price=80&max_price=150')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => {
      const price = parseFloat(p.basePrice)
      return price >= 80 && price <= 150
    })).toBe(true)
  })
  test('amenities filter: single amenity', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&amenities=wifi')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => p.amenities.includes('wifi'))).toBe(true)
  })
  test('amenities filter: multiple amenities', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&amenities=wifi,kitchen')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p =>
      p.amenities.includes('wifi') && p.amenities.includes('kitchen')
    )).toBe(true)
  })
  test('combined filters', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=2&min_price=50&max_price=200&amenities=wifi')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => {
      const price = parseFloat(p.basePrice)
      return p.address.city === 'Berlin' &&
             p.capacity >= 2 &&
             price >= 50 &&
             price <= 200 &&
             p.amenities.includes('wifi')
    })).toBe(true)
  })
  test('sort: price_asc (default)', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(2)
    for (let i = 1; i < properties.length; i++) {
      expect(parseFloat(properties[i].basePrice)).toBeGreaterThanOrEqual(
        parseFloat(properties[i - 1].basePrice)
      )
    }
  })
  test('sort: price_asc explicit', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&sort=price_asc')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(2)
    for (let i = 1; i < properties.length; i++) {
      expect(parseFloat(properties[i].basePrice)).toBeGreaterThanOrEqual(
        parseFloat(properties[i - 1].basePrice)
      )
    }
  })
  test('sort: price_desc', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&sort=price_desc')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(2)
    for (let i = 1; i < properties.length; i++) {
      expect(parseFloat(properties[i].basePrice)).toBeLessThanOrEqual(
        parseFloat(properties[i - 1].basePrice)
      )
    }
  })
  test('sort: rating_desc', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&sort=rating_desc')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(2)
    for (let i = 1; i < properties.length; i++) {
      const prevRating = properties[i - 1].avgRating
      const currRating = properties[i].avgRating
      if (prevRating !== null && currRating !== null) {
        expect(parseFloat(currRating)).toBeLessThanOrEqual(parseFloat(prevRating))
      }
      if (prevRating === null) {
        expect(currRating).toBeNull()
      }
    }
  })
  test('sort: rating_asc', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&sort=rating_asc')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(2)
    let lastNonNullIndex = -1
    for (let i = 0; i < properties.length; i++) {
      if (properties[i].avgRating !== null) {
        lastNonNullIndex = i
      }
    }
    for (let i = 1; i <= lastNonNullIndex; i++) {
      const prevRating = properties[i - 1].avgRating
      const currRating = properties[i].avgRating
      
      if (prevRating !== null && currRating !== null) {
        expect(parseFloat(currRating)).toBeGreaterThanOrEqual(parseFloat(prevRating))
      }
    }
    for (let i = lastNonNullIndex + 1; i < properties.length; i++) {
      expect(properties[i].avgRating).toBeNull()
    }
  })
  test('sort: invalid value', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&sort=invalid')
    expect(r.status).toBe(400)
  })
  test('limit', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&limit=1')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBe(1)
  })
  test('offset', async () => {
    const r1 = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&limit=2')
    const { data: properties1 } = await r1.json()
    const r2 = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&limit=1&offset=1')
    const { data: properties2 } = await r2.json()
    expect(properties2[0].id).toBe(properties1[1].id)
  })
  test('limit and offset with filters', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=2&limit=1&offset=0')
    const { data: properties, meta } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBe(1)
    expect(meta.limit).toBe(1)
    expect(meta.offset).toBe(0)
  })
  test('excludes booked properties: overlapping dates', async () => {
    // booking2 существует для property2 с датами 2025-06-01 до 2025-06-05 и статусом 'confirmed'
    const r = await fetch('http://localhost:8080/properties/search?city=Miami&check_in=2025-06-02&check_out=2025-06-04')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    // property2 не должно быть в результатах, так как оно забронировано
    expect(properties.every(p => p.id !== property2.id)).toBe(true)
  })
  test('excludes booked properties: check_in during booking', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Miami&check_in=2025-06-03&check_out=2025-06-10')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.every(p => p.id !== property2.id)).toBe(true)
  })
  test('excludes booked properties: check_out during booking', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Miami&check_in=2025-05-25&check_out=2025-06-03')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.every(p => p.id !== property2.id)).toBe(true)
  })
  test('excludes booked properties: booking within search dates', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Miami&check_in=2025-05-25&check_out=2025-06-10')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.every(p => p.id !== property2.id)).toBe(true)
  })
  test('includes properties with non-overlapping bookings: before', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2025-05-10&check_out=2025-05-15')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    // property должно быть доступно, так как даты не пересекаются
    const foundProperty = properties.find(p => p.id === property.id)
    expect(foundProperty).toBeDefined()
  })
  test('includes properties with non-overlapping bookings: after', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2025-04-20&check_out=2025-04-25')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    const foundProperty = properties.find(p => p.id === property.id)
    expect(foundProperty).toBeDefined()
  })
  test('search in different city: Miami', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Miami&check_in=2026-06-01&check_out=2026-06-05')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBeGreaterThanOrEqual(1)
    expect(properties.every(p => p.address.city === 'Miami')).toBe(true)
  })
  test('search with no results: non-existent city', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=NonExistentCity&check_in=2026-06-01&check_out=2026-06-05')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBe(0)
  })
  test('search with no results: too high min_price', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&min_price=10000')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBe(0)
  })
  test('search with no results: too many guests', async () => {
    const r = await fetch('http://localhost:8080/properties/search?city=Berlin&check_in=2026-06-01&check_out=2026-06-05&guests=100')
    const { data: properties } = await r.json()
    expect(r.status).toBe(200)
    expect(properties.length).toBe(0)
  })
  afterAll(() => {
    console.log({
      host,
      guest,
      property,
      booking,
    })
  })
})
