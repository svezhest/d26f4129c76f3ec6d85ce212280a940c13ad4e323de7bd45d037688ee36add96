import { DataTypes, Model } from 'sequelize'
import { sequelize } from './sequelize'
import { PropertyModel } from './property'
import { UserModel } from './user'

interface BookingAttributes {
  id?: string;
  propertyId: string;
  guestId: string;
  checkIn: string;
  checkOut: string;
  totalPrice: number;
  currencyCode: string;
  status: 'pending' | 'confirmed' | 'cancelled' | 'finished';
  createdAt?: Date;
  updatedAt?: Date;
}

export class BookingModel extends Model<BookingAttributes> {
    declare id: string
    declare propertyId: string
    declare guestId: string
    declare checkIn: string
    declare checkOut: string
    declare totalPrice: number
    declare currencyCode: string
    declare status: 'pending' | 'confirmed' | 'cancelled' | 'finished'
    declare readonly createdAt: Date
    declare readonly updatedAt: Date
}

BookingModel.init(
    {
        id: {
            type: DataTypes.UUID,
            primaryKey: true,
            defaultValue: DataTypes.UUIDV4,
        },
        propertyId: {
            type: DataTypes.UUID,
            allowNull: false,
            field: 'property_id',
            references: {
                model: PropertyModel,
                key: 'id',
            },
            onDelete: 'RESTRICT',
        },
        guestId: {
            type: DataTypes.UUID,
            allowNull: false,
            field: 'guest_id',
            references: {
                model: UserModel,
                key: 'id',
            },
            onDelete: 'RESTRICT',
        },
        checkIn: {
            type: DataTypes.DATEONLY,
            field: 'check_in',
            allowNull: false,
        },
        checkOut: {
            type: DataTypes.DATEONLY,
            field: 'check_out',
            allowNull: false,
        },
        totalPrice: {
            type: DataTypes.DECIMAL(10, 2),
            allowNull: false,
            field: 'total_price',
            validate: { min: 0 },
        },
        currencyCode: {
            type: DataTypes.CHAR(3),
            allowNull: false,
            field: 'currency_code',
            onDelete: 'RESTRICT',
        },
        status: {
            type: DataTypes.TEXT,
            allowNull: false,
            defaultValue: 'pending',
            validate: { isIn: [['pending', 'confirmed', 'cancelled', 'finished']] },
        },
    },
    {
        sequelize,
        modelName: 'Booking',
        tableName: 'bookings',
        timestamps: true,
        indexes: [
            { fields: ['property_id'] },
            { fields: ['guest_id'] },
            { fields: ['status'] },
            { fields: ['check_in', 'check_out'] },
            {
                fields: ['check_in', 'check_out'],
                name: 'bookings_availability',
                where: { status: ['finished', 'confirmed'] },
            },
        ],
    }
)
