#!/bin/sh
set -eu
case "$CALIDAD_DEMO_PASSWORD" in ''|*[!a-zA-Z0-9]*) exit 1;; esac
MYSQL_PWD="$MYSQL_ROOT_PASSWORD" mysql --protocol=socket -u root "$MYSQL_DATABASE" <<SQL
CREATE USER 'consulta_demo'@'%' IDENTIFIED BY '${CALIDAD_DEMO_PASSWORD}';
GRANT SELECT, INSERT, UPDATE, DELETE ON calidad_demo.* TO 'consulta_demo'@'%';
CREATE USER '0ba4401d6c58611'@'%' IDENTIFIED BY '${CALIDAD_DEMO_PASSWORD}';
GRANT SELECT, INSERT, UPDATE, DELETE ON calidad_demo.* TO '0ba4401d6c58611'@'%';
SQL
