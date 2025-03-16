import { DataTypes, Model } from 'sequelize'
import { sequelize } from './sequelize'
import { UserModel } from './user'

interface PropertyAttributes {
  id?: string;
  hostId: string;
  title: string;
  description?: string | null;
  type: 'apartment' | 'house' | 'room' | 'studio' | 'villa' | 'other';
  capacity: number;
  basePrice: number;
  currencyCode: string;
  maxGuests?: number | null;
  cleaningFee?: number | null;
  amenities?: string[];
  avgRating?: number | null;
  reviewCount?: number;
  addressLine1?: string | null;
  addressLine2?: string | null;
  addressCity: string;
  addressCountry: string;
  addressLatitude?: number | null;
  addressLongitude?: number | null;
  createdAt?: Date;
  updatedAt?: Date;
}

export class PropertyModel extends Model<PropertyAttributes> {
    declare id: string
    declare hostId: string
    declare title: string
    declare description: string | null
    declare type: 'apartment' | 'house' | 'room' | 'studio' | 'villa' | 'other'
    declare capacity: number
    declare basePrice: number
    declare currencyCode: string
    declare maxGuests: number | null
    declare cleaningFee: number | null
    declare amenities: string[]
    declare avgRating: number | null
    declare reviewCount: number
    declare addressLine1: string | null
    declare addressLine2: string | null
    declare addressCity: string
    declare addressCountry: string
    declare addressLatitude: number | null
    declare addressLongitude: number | null
    declare readonly createdAt: Date
    declare readonly updatedAt: Date
}

PropertyModel.init(
    {
        id: {
            type: DataTypes.UUID,
            primaryKey: true,
            defaultValue: DataTypes.UUIDV4,
        },
        hostId: {
            type: DataTypes.UUID,
            allowNull: false,
            field: 'host_id',
            references: {
                model: UserModel,
                key: 'id',
            },
            onDelete: 'RESTRICT',
        },
        title: {
            type: DataTypes.TEXT,
            allowNull: false,
            validate: { len: [3, 255] },
        },
        description: {
            type: DataTypes.TEXT,
            allowNull: true,
        },
        type: {
            type: DataTypes.TEXT,
            allowNull: false,
            validate: { isIn: [['apartment', 'house', 'room', 'studio', 'villa', 'other']] },
        },
        capacity: {
            type: DataTypes.INTEGER,
            allowNull: false,
            validate: { min: 1 },
        },
        basePrice: {
            type: DataTypes.DECIMAL(10, 2),
            allowNull: false,
            field: 'base_price',
            validate: { min: 0 },
        },
        currencyCode: {
            type: DataTypes.CHAR(3),
            allowNull: false,
            field: 'currency_code',
        },
        maxGuests: {
            type: DataTypes.INTEGER,
            allowNull: true,
            validate: { min: 1 },
        },
        cleaningFee: {
            type: DataTypes.DECIMAL(10, 2),
            allowNull: true,
            field: 'cleaning_fee',
            validate: { min: 0 },
        },
        amenities: {
            type: DataTypes.ARRAY(DataTypes.TEXT),
            allowNull: false,
            defaultValue: [],
        },
        avgRating: {
            type: DataTypes.DECIMAL(3, 2),
            allowNull: true,
            field: 'avg_rating',
        },
        reviewCount: {
            type: DataTypes.INTEGER,
            allowNull: false,
            defaultValue: 0,
            field: 'review_count',
        },
        addressCity: {
            type: DataTypes.TEXT,
            allowNull: false,
            field: 'address_city',
        },
        addressCountry: {
            type: DataTypes.STRING(2),
            allowNull: false,
            field: 'address_country',
        },
        addressLatitude: {
            type: DataTypes.DOUBLE,
            allowNull: true,
        },
        addressLongitude: {
            type: DataTypes.DOUBLE,
            allowNull: true,
        },
        addressLine1: {
            type: DataTypes.TEXT,
            allowNull: true,
        },
        addressLine2: {
            type: DataTypes.TEXT,
            allowNull: true,
        },
    },
    {
        sequelize,
        modelName: 'Property',
        tableName: 'properties',
        timestamps: true,
        indexes: [
            { fields: ['host_id'] },
            { fields: ['type'] },
            { fields: ['base_price'] },
            {
                fields: ['amenities'],
                using: 'GIN',
                name: 'idx_properties_amenities_gin',
            },
            {
                fields: ['avg_rating'],
                name: 'idx_properties_avg_rating',
            },
        ],
    }
)
