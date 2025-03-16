FROM node:20-alpine

WORKDIR /usr/src/app

COPY package*.json ./

RUN npm install

COPY tsconfig.json ./
COPY src ./src
COPY openapi.yaml ./

RUN npm run build

EXPOSE 8080

CMD ["npm", "start"]
