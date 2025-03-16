import { DataTypes, Model } from 'sequelize'
import { sequelize } from './sequelize'

interface UserAttributes {
  email: string;
  fullName: string;
  phone?: string | null;
  id?: string;
  isGuest: boolean;
  isHost: boolean;
  createdAt?: Date;
  updatedAt?: Date;
}

export class UserModel extends Model<UserAttributes> {
    declare id: string
    declare email: string
    declare fullName: string
    declare phone: string | null
    declare isGuest: boolean
    declare isHost: boolean
    declare readonly createdAt: Date
    declare readonly updatedAt: Date
}

UserModel.init(
    {
        email: {
            type: DataTypes.TEXT,
            allowNull: false,
        },
        fullName: {
            type: DataTypes.TEXT,
            allowNull: false,
        },
        phone: {
            type: DataTypes.STRING(50),
            allowNull: true,
        },
        id: {
            type: DataTypes.UUID,
            primaryKey: true,
            defaultValue: DataTypes.UUIDV4,
        },
        isGuest: {
            type: DataTypes.BOOLEAN,
            allowNull: false,
            defaultValue: false,
        },
        isHost: {
            type: DataTypes.BOOLEAN,
            allowNull: false,
            defaultValue: false,
        },
    },
    {
        sequelize,
        modelName: 'User',
        tableName: 'users',
        timestamps: true,
        indexes: [
            { fields: ['email'] },
            { fields: ['phone'] },
            { fields: ['isGuest'] },
            { fields: ['isHost'] },
        ],
    }
)
