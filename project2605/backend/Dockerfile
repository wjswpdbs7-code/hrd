FROM node:20-alpine
WORKDIR /app
COPY backend/package.json ./
RUN npm install
COPY backend/ ./
COPY .env.example ./.env.example
EXPOSE 9522
# 시작 시 마이그레이션 후 서버 기동 (DB 준비 대기는 compose healthcheck 로 보장)
CMD sh -c "npm run db:migrate && npm run db:seed || true; npm run dev"
