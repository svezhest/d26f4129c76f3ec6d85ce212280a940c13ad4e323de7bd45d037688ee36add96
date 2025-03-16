import { DataTypes, Model } from 'sequelize'
import { sequelize } from './sequelize'
import { BookingModel } from './booking'
import { UserModel } from './user'

interface ReviewAttributes {
  id?: string;
  bookingId: string;
  guestId: string;
  rating: number;
  comment?: string| null;
  createdAt?: Date;
  updatedAt?: Date;
}

export class ReviewModel extends Model<ReviewAttributes> {
    declare id: string
    declare bookingId: string
    declare guestId: string
    declare rating: number
    declare comment: string | null
    declare readonly createdAt: Date
    declare readonly updatedAt: Date
}

ReviewModel.init(
    {
        id: {
            type: DataTypes.UUID,
            primaryKey: true,
            defaultValue: DataTypes.UUIDV4,
        },
        bookingId: {
            type: DataTypes.UUID,
            allowNull: false,
            unique: true,
            field: 'booking_id',
            references: {
                model: BookingModel,
                key: 'id',
            },
            onDelete: 'CASCADE',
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
        rating: {
            type: DataTypes.INTEGER,
            allowNull: false,
            validate: {
                min: 1,
                max: 5,
            },
        },
        comment: {
            type: DataTypes.TEXT,
            allowNull: true,
            validate: { len: [0, 1000] },
        },
    },
    {
        sequelize,
        modelName: 'Review',
        tableName: 'reviews',
        timestamps: true,
        indexes: [
            { fields: ['booking_id'] },
            { fields: ['guest_id'] },
        ],
    }
)
