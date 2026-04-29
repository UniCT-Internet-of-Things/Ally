#!/bin/bash

echo "========================================="
echo " 📡 INIZIALIZZAZIONE AMBIENTE ALLY 📡"
echo "========================================="

DB_NAME="ally_db"

read -p "👤 Scegli l'username MariaDB per il server (es. root): " DB_USER

read -sp "🔑 Scegli la password per questo utente (premi Invio per lasciare vuoto): " DB_PASS
echo ""
echo ""

echo "⏳ Generazione ricetta SQL in corso..."
cat <<EOF > setup_db.sql
CREATE DATABASE IF NOT EXISTS $DB_NAME;
CREATE USER IF NOT EXISTS '$DB_USER'@'localhost' IDENTIFIED BY '$DB_PASS';
GRANT ALL PRIVILEGES ON $DB_NAME.* TO '$DB_USER'@'localhost';
FLUSH PRIVILEGES;
EOF

echo "⚠️  Per creare il database, serve l'autorizzazione di root di MariaDB."
echo "👉 Inserisci la password di root (premi Invio se non hai mai impostato una password):"
mysql -u root -p < setup_db.sql

# Pulizia di sicurezza
rm setup_db.sql
echo "✅ Database configurato e credenziali temporanee distrutte."

echo "⏳ Configurazione di Spring Boot in corso..."
mkdir -p src/main/resources
cat <<EOF > src/main/resources/application.properties
# Configurazione Server
server.port=8080
spring.application.name=ally-server

# Connessione MariaDB
spring.datasource.url=jdbc:mariadb://localhost:3306/$DB_NAME
spring.datasource.username=$DB_USER
spring.datasource.password=$DB_PASS
spring.datasource.driver-class-name=org.mariadb.jdbc.Driver

# Configurazione JPA / Hibernate
spring.jpa.hibernate.ddl-auto=update
spring.jpa.show-sql=false
spring.jpa.properties.hibernate.format_sql=true
spring.jpa.database-platform=org.hibernate.dialect.MariaDBDialect
spring.thymeleaf.cache=false
EOF

echo "========================================="
echo " 🎉 INIZIALIZZAZIONE COMPLETATA! 🎉"
echo "========================================="
echo "Avvio automatico del server..."
echo ""
sleep 2

if [ -f "./run.sh" ]; then
    ./run.sh
else
    echo "⚠️ File run.sh non trovato. Avvia il server manualmente con: ./mvnw spring-boot:run"
fi