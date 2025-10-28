FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    g++ make curl git \
    libpqxx-dev libpq-dev \
    libcurl4-openssl-dev nlohmann-json3-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN g++ -std=c++17 -O2 -o serviceA main.cpp data_read.cpp db_operations.cpp -lpqxx -lpq -lcurl -lpthread

EXPOSE 8081
CMD ["./serviceA"]
