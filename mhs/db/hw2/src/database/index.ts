import { sequelize } from './sequelize'

import { UserModel } from './user'
import { PropertyModel } from './property'
import { BookingModel } from './booking'
import { ReviewModel } from './review'
import { PaymentModel } from './payment'


const setupAssociations = () => {
    PropertyModel.belongsTo(UserModel, {
        foreignKey: 'hostId',
        as: 'host',
    })
    UserModel.hasMany(PropertyModel, {
        foreignKey: 'hostId',
        as: 'hostedProperties',
    })

    BookingModel.belongsTo(PropertyModel, {
        foreignKey: 'propertyId',
        as: 'property',
    })
    PropertyModel.hasMany(BookingModel, {
        foreignKey: 'propertyId',
        as: 'bookings',
    })

    BookingModel.belongsTo(UserModel, {
        foreignKey: 'guestId',
        as: 'guest',
    })
    UserModel.hasMany(BookingModel, {
        foreignKey: 'guestId',
        as: 'bookings',
    })
    
    ReviewModel.belongsTo(BookingModel, {
        foreignKey: 'bookingId',
        as: 'booking',
    })
    BookingModel.hasOne(ReviewModel, {
        foreignKey: 'bookingId',
        as: 'review',
    })

    ReviewModel.belongsTo(UserModel, {
        foreignKey: 'guestId',
        as: 'guest',
    })
    UserModel.hasMany(ReviewModel, {
        foreignKey: 'guestId',
        as: 'reviews',
    })
    
    PaymentModel.belongsTo(BookingModel, {
        foreignKey: 'bookingId',
        as: 'booking',
    })
    BookingModel.hasMany(PaymentModel, {
        foreignKey: 'bookingId',
        as: 'payments',
    })
}

const initWithData = async () => {
    try {
        const host1 = await UserModel.create({
            email: 'ivan.petrov@example.com',
            fullName: 'Иван Петров',
            phone: '+79161234567',
            isGuest: false,
            isHost: true,
        })

        const host2 = await UserModel.create({
            email: 'maria.sidorova@example.com',
            fullName: 'Мария Сидорова',
            phone: '+79167654321',
            isGuest: false,
            isHost: true,
        })

        const guest = await UserModel.create({
            email: 'alex.ivanov@example.com',
            fullName: 'Алексей Иванов',
            phone: '+79169876543',
            isGuest: true,
            isHost: false,
        })
        
        console.log('Users created successfully')

        
        const property1 = await PropertyModel.create({
            hostId: host1.id,
            title: 'Уютная квартира в центре Москвы',
            description: 'Прекрасная двухкомнатная квартира рядом с метро Тверская. Идеально для туристов и деловых поездок.',
            type: 'apartment',
            capacity: 4,
            basePrice: 5000,
            currencyCode: 'RUB',
            maxGuests: 4,
            cleaningFee: 1000,
            amenities: ['wifi', 'kitchen', 'heating', 'tv'],
            addressLine1: 'ул. Тверская, д. 15, кв. 42',
            addressCity: 'Москва',
            addressCountry: 'RU',
            addressLatitude: 55.7558,
            addressLongitude: 37.6173,
        })

        const property2 = await PropertyModel.create({
            hostId: host1.id,
            title: 'Студия на Невском проспекте',
            description: 'Современная студия в самом сердце Санкт-Петербурга с видом на Невский проспект.',
            type: 'studio',
            capacity: 2,
            basePrice: 3500,
            currencyCode: 'RUB',
            maxGuests: 2,
            cleaningFee: 800,
            amenities: ['wifi', 'air_conditioning', 'tv', 'netflix'],
            addressLine1: 'Невский проспект, д. 28',
            addressCity: 'Санкт-Петербург',
            addressCountry: 'RU',
            addressLatitude: 59.9343,
            addressLongitude: 30.3351,
        })

        
        const property3 = await PropertyModel.create({
            hostId: host2.id,
            title: 'Просторная квартира на Арбате',
            description: 'Трехкомнатная квартира на знаменитом Арбате. Рядом множество кафе, ресторанов и достопримечательностей.',
            type: 'apartment',
            capacity: 6,
            basePrice: 7000,
            currencyCode: 'RUB',
            maxGuests: 6,
            cleaningFee: 1500,
            amenities: ['wifi', 'parking', 'kitchen', 'washer', 'dryer', 'balcony'],
            addressLine1: 'ул. Арбат, д. 10, кв. 5',
            addressCity: 'Москва',
            addressCountry: 'RU',
            addressLatitude: 55.7522,
            addressLongitude: 37.5932,
        })

        const property4 = await PropertyModel.create({
            hostId: host2.id,
            title: 'Комфортная квартира в историческом центре СПб',
            description: 'Уютная квартира в тихом районе исторического центра Санкт-Петербурга.',
            type: 'apartment',
            capacity: 3,
            basePrice: 4500,
            currencyCode: 'RUB',
            maxGuests: 4,
            cleaningFee: 1000,
            amenities: ['wifi', 'heating', 'kitchen', 'smoke_detector'],
            addressLine1: 'Литейный проспект, д. 55',
            addressCity: 'Санкт-Петербург',
            addressCountry: 'RU',
            addressLatitude: 59.9465,
            addressLongitude: 30.3565,
        })

        
        const booking1 = await BookingModel.create({
            propertyId: property1.id,
            guestId: guest.id,
            checkIn: '2024-11-01',
            checkOut: '2024-11-05',
            totalPrice: 21000, 
            currencyCode: 'RUB',
            status: 'finished',
        })

        
        const booking2 = await BookingModel.create({
            propertyId: property3.id,
            guestId: guest.id,
            checkIn: '2024-12-10',
            checkOut: '2024-12-13',
            totalPrice: 22500, 
            currencyCode: 'RUB',
            status: 'finished',
        })

        
        await PaymentModel.create({
            bookingId: booking1.id,
            amount: 21000,
            currencyCode: 'RUB',
            method: 'card',
            status: 'captured',
            processedAt: new Date('2024-10-25T10:30:00Z'),
        })

        await PaymentModel.create({
            bookingId: booking2.id,
            amount: 22500,
            currencyCode: 'RUB',
            method: 'card',
            status: 'captured',
            processedAt: new Date('2024-12-05T14:20:00Z'),
        })

        
        await ReviewModel.create({
            bookingId: booking1.id,
            guestId: guest.id,
            rating: 5,
            comment: 'Отличная квартира! Все было чисто, удобное расположение, хозяин очень отзывчивый. Обязательно вернемся еще!',
        })

        await ReviewModel.create({
            bookingId: booking2.id,
            guestId: guest.id,
            rating: 4,
            comment: 'Хорошая квартира в центре, но немного шумно из-за близости к дороге. В целом все понравилось.',
        })

        console.log('Data initialization completed!')
    } catch (error) {
        console.error('Error initializing data:', error)
        throw error
    }
}

export const initDatabase = async () => {
    global.sequelize = sequelize

    try {
        await sequelize.authenticate()
        console.log('Connection has been established successfully.')
    } catch (error) {
        console.error('Unable to connect to the database:', error)
    }

    
    setupAssociations()

    const isDev = process.env.IS_DEV === 'true'
    await sequelize.sync({ force: isDev })

    
    // Initialize triggers for automatic rating updates
    try {
        const triggersSQL = `CREATE OR REPLACE FUNCTION update_property_rating()
RETURNS TRIGGER AS $$
DECLARE
  v_property_id UUID;
  v_avg_rating DECIMAL(3, 2);
  v_review_count INTEGER;
BEGIN
  IF TG_OP = 'DELETE' THEN
    SELECT b.property_id INTO v_property_id
    FROM bookings b
    WHERE b.id = OLD.booking_id;
  ELSE
    SELECT b.property_id INTO v_property_id
    FROM bookings b
    WHERE b.id = NEW.booking_id;
  END IF;

  SELECT 
    ROUND(AVG(r.rating)::numeric, 2),
    COUNT(r.id)::integer
  INTO v_avg_rating, v_review_count
  FROM reviews r
  JOIN bookings b ON b.id = r.booking_id
  WHERE b.property_id = v_property_id;

  UPDATE properties
  SET 
    avg_rating = v_avg_rating,
    review_count = v_review_count
  WHERE id = v_property_id;

  RETURN NULL;
END;
$$ LANGUAGE plpgsql;

DROP TRIGGER IF EXISTS trg_review_insert_update_rating ON reviews;
CREATE TRIGGER trg_review_insert_update_rating
AFTER INSERT ON reviews
FOR EACH ROW
EXECUTE FUNCTION update_property_rating();

DROP TRIGGER IF EXISTS trg_review_update_update_rating ON reviews;
CREATE TRIGGER trg_review_update_update_rating
AFTER UPDATE OF rating ON reviews
FOR EACH ROW
EXECUTE FUNCTION update_property_rating();

DROP TRIGGER IF EXISTS trg_review_delete_update_rating ON reviews;
CREATE TRIGGER trg_review_delete_update_rating
AFTER DELETE ON reviews
FOR EACH ROW
EXECUTE FUNCTION update_property_rating();
`
        await sequelize.query(triggersSQL)
        console.log('Database triggers initialized successfully')
    } catch (error) {
        console.error('Error initializing triggers:', error)
    }

    if (isDev) {
        await initWithData();
    }
}


export { UserModel } from './user'
export { PropertyModel } from './property'
export { BookingModel } from './booking'
export { ReviewModel } from './review'
export { PaymentModel } from './payment'
