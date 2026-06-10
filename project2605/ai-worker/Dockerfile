FROM node:20-alpine
WORKDIR /app
COPY ai-worker/package.json ./
RUN npm install
COPY ai-worker/ ./
CMD ["npm", "start"]
