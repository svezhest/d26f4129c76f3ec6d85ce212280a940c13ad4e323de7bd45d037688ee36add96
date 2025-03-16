import { DataTypes, Model } from 'sequelize'
import { sequelize } from './sequelize'
import { BookingModel } from './booking'

interface PaymentAttributes {
  id?: string;
  bookingId: string;
  amount: number;
  currencyCode: string;
  method?: string | null;
  status: 'pending' | 'authorized' | 'captured' | 'failed' | 'refunded';
  processedAt?: Date;
  createdAt?: Date;
  updatedAt?: Date;
}

export class PaymentModel extends Model<PaymentAttributes> {
    declare id: string
    declare bookingId: string
    declare amount: number
    declare currencyCode: string
    declare method: string | null
    declare status: 'pending' | 'authorized' | 'captured' | 'failed' | 'refunded'
    declare processedAt: Date | null
    declare readonly createdAt: Date
    declare readonly updatedAt: Date
}

PaymentModel.init(
    {
        id: {
            type: DataTypes.UUID,
            primaryKey: true,
            defaultValue: DataTypes.UUIDV4,
        },
        bookingId: {
            type: DataTypes.UUID,
            allowNull: false,
            field: 'booking_id',
            references: {
                model: BookingModel,
                key: 'id',
            },
            onDelete: 'RESTRICT',
        },
        amount: {
            type: DataTypes.DECIMAL(10, 2),
            allowNull: false,
            validate: { min: 0 },
        },
        currencyCode: {
            type: DataTypes.CHAR(3),
            allowNull: false,
            field: 'currency_code',
            onDelete: 'RESTRICT',
        },
        method: {
            type: DataTypes.TEXT,
            allowNull: true,
        },
        status: {
            type: DataTypes.TEXT,
            allowNull: false,
            defaultValue: 'pending',
            validate: { isIn: [['pending', 'authorized', 'captured', 'failed', 'refunded']] },
        },
        processedAt: {
            type: DataTypes.DATE,
            allowNull: true,
        },
    },
    {
        sequelize,
        modelName: 'Payment',
        tableName: 'payments',
        timestamps: true,
        indexes: [
            { fields: ['booking_id'] },
            { fields: ['status'] },
        ],
    }
)
