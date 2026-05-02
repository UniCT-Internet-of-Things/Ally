#!/bin/bash

echo "========================================="
echo " 📡 INIZIALIZZAZIONE AMBIENTE ALLY 📡"
echo "========================================="

echo "--- SETUP DATABASE ---"
read -p "🗄️  Scegli il nome del database [Default: ally_db]: " DB_NAME
DB_NAME=${DB_NAME:-ally_db}

read -p "👤 Scegli l'username MariaDB (es. root): " DB_USER
read -sp "🔑 Scegli la password per $DB_USER (premi Invio per lasciare vuoto): " DB_PASS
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
mysql -u root -p < setup_db.sql
rm setup_db.sql
echo "✅ Database '$DB_NAME' configurato con successo."
echo ""

echo "--- SETUP SICUREZZA (HTTPS & SSL) ---"
echo "Per far funzionare il motore 3D sui dispositivi della rete, il server necessita di un certificato di sicurezza."
read -p "🏷️  Inserisci il nome del progetto/organizzazione [Default: localhost]: " SSL_ORG
SSL_ORG=${SSL_ORG:-localhost}

read -sp "🔒 Inserisci una password per il Keystore SSL [Default: password]: " SSL_PASS
echo ""
SSL_PASS=${SSL_PASS:-password}

mkdir -p src/main/resources
echo "⏳ Generazione certificato SSL auto-firmato in corso..."
keytool -genkeypair -alias ally -keyalg RSA -keysize 2048 -storetype PKCS12 -keystore src/main/resources/ally.p12 -validity 3650 -storepass "$SSL_PASS" -dname "CN=$SSL_ORG, OU=Development, O=$SSL_ORG, L=Localhost, ST=Local, C=IT" > /dev/null 2>&1
echo "✅ Certificato SSL generato."
echo ""

echo "--- SETUP PALANTÌR ADMIN ---"
echo "Inserisci una password per sbloccare le funzioni di amministratore nella dashboard 3D."
read -sp "🔑 Password Admin [Default: admin]: " ADMIN_PASS
echo ""
ADMIN_PASS=${ADMIN_PASS:-admin}
echo ""

echo "⏳ Configurazione di Spring Boot in corso..."
cat <<EOF > src/main/resources/application.properties
# Configurazione Server (HTTPS abilitato per WASM SharedArrayBuffer)
server.port=8443
spring.application.name=ally-server
server.ssl.key-store=classpath:ally.p12
server.ssl.key-store-password=$SSL_PASS
server.ssl.key-store-type=PKCS12
server.ssl.key-alias=ally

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

# Sicurezza Dashboard
ally.admin.password=$ADMIN_PASS
EOF
echo "✅ application.properties aggiornato."

echo "========================================="
echo " 🎉 INIZIALIZZAZIONE COMPLETATA! 🎉"
echo "========================================="
echo "Avvio automatico del server..."
sleep 2

if [ -f "./run.sh" ]; then
    ./run.sh
else
    echo "⚠️ File run.sh non trovato. Avvia manualmente con: ./mvnw spring-boot:run"
fi