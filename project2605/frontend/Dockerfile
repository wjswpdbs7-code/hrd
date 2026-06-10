FROM node:20-alpine
WORKDIR /app
COPY frontend/package.json ./
RUN npm install
COPY frontend/ ./
EXPOSE 9502
# dev 서버(9502, host 0.0.0.0, allowedHosts: p2.sumzip.com)
CMD ["npm", "run", "dev"]
