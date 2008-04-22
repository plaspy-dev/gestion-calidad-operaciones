# Quality and operations management / Gestión de calidad y operaciones

[English](#english) · [Español](#español)

## English

Legacy Windows application for purchase requests, quality audits and internal operations

> [!WARNING]
> Status: Legacy.

### Overview

The 2008-04-22 snapshot contains the Win32 operator workspace. The navigator opens the forms registered in this edition.

### Features

- Use the correspondence views to review incoming and outgoing items and their replies.
- Open the purchase-order forms to review the order and supplier information.
- Track incoming and outgoing correspondence and file the related responses.
- Review supplier records and evaluations before purchasing.
- Prepare purchase orders and review the supporting supplier information.
- Manage operator accounts, permissions and organization records.
- Open technical files and review the associated documents.
- Look up suppliers and record supplier evaluations.
- Review purchasing requests and the corresponding orders.
- Review incoming correspondence and responses.

### Requirements

The recovered Win32 solution uses MSVC v145, MFC, the Windows SDK and the MySQL 5.0.16 Win32 client SDK. The isolated demo requires Docker Compose.

### Getting started

Download the [official MySQL 5.0.16 Win32 ZIP](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) and check its SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` with `Get-FileHash`. From `mysql-5.0.16-win32/`, copy `include/` into a new client SDK directory, then copy `lib/opt/libmysql.lib` and `lib/opt/libmysql.dll` alongside `include/`. Set `MySqlSdkDir` to that directory. Copy `libmysql.dll` alongside the program before running it.

Set `CALIDAD_DEMO_ROOT` and `CALIDAD_DEMO_PASSWORD` in the current shell to different invented values. Start MySQL with `docker compose -f demo/compose.yaml up -d`. Open the program and sign in at `127.0.0.1:33361`, schema `calidad_demo`, using `consulta_demo` and `CALIDAD_DEMO_PASSWORD`. After the trial run `docker compose -f demo/compose.yaml down --volumes`.

The reconstructed solution uses the MySQL 5.0.16 Win32 client headers and import library. The current verification environment uses MSBuild 18.11.1 and Windows SDK 10.0.26100.0.

Use Developer PowerShell with the v145 C++ tools, Win32 MFC, the Windows SDK and the Win32 MySQL Client SDK.

```powershell
MSBuild gestion-calidad-operaciones.sln /m:1 /p:Configuration=Release /p:Platform=Win32 /p:MySqlSdkDir=C:\sdk\mysql-win32
```

For any runtime check, configure an isolated database with fictional records and the database structure required by this edition.

The archived third-party components are listed in [Third-party notices](THIRD-PARTY-NOTICES.md).

### Usage

Start the local fixture with fresh fictional credentials. Put the SDK runtime beside the built executable and open the module navigator with the demonstration operator.

### Project structure

- `Administrador/` — operator, permission and organization forms.
- `appt/` — shared application settings.
- `demo/` — fictional local database and demo settings.
- `Template/` — desktop frame and document navigator.
- `vendor/` — shared build inputs.

### Contributing

For documentation or build changes, describe the archived edition and include the steps to reproduce your result.

### Support

For build or demo questions, open an issue with the commit, tool version and command. Remove private data from attached logs.

### History

Use the commit history to compare this snapshot and the recovery notes with later editions.

### License

[MIT License](LICENSE).

---

## Español

Legado · aplicación Windows para gestionar solicitudes de compra, auditorías de calidad y operaciones internas

> [!WARNING]
> Estado: legado.

### Descripción general

El corte del 2008-04-22 conserva el entorno Win32 del operador. El navegador abre los formularios registrados en esta edición.

### Funciones

- Usa las vistas de correspondencia para consultar los elementos recibidos y enviados junto a sus respuestas.
- Abre los formularios de órdenes de compra para consultar la orden y los datos del proveedor.
- Sigue la correspondencia recibida y enviada y archiva las respuestas relacionadas.
- Consulta las fichas y evaluaciones de proveedores antes de comprar.
- Prepara órdenes de compra y consulta la información de respaldo del proveedor.
- Gestiona cuentas de operador, permisos y registros de entidades.
- Abre fichas técnicas y consulta sus documentos.
- Consulta proveedores y registra sus evaluaciones.
- Consulta las solicitudes de compra y sus órdenes.
- Consulta la correspondencia recibida y sus respuestas.

### Requisitos

La solución Win32 recuperada usa MSVC v145, MFC, el SDK de Windows y el SDK cliente MySQL 5.0.16 para Win32. La demo aislada requiere Docker Compose.

### Cómo empezar

Descarga el [ZIP oficial de MySQL 5.0.16 para Win32](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) y comprueba su SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` con `Get-FileHash`. Desde `mysql-5.0.16-win32/`, copia `include/` a una carpeta nueva para el SDK cliente. Copia `lib/opt/libmysql.lib` y `lib/opt/libmysql.dll` junto a `include/`. Indica esa carpeta en `MySqlSdkDir` y copia `libmysql.dll` junto al ejecutable antes de abrirlo.

Asigna a `CALIDAD_DEMO_ROOT` y `CALIDAD_DEMO_PASSWORD` dos valores ficticios distintos en esta consola. Inicia MySQL con `docker compose -f demo/compose.yaml up -d`. Abre el programa e ingresa en `127.0.0.1:33361`, base `calidad_demo`, con `consulta_demo` y `CALIDAD_DEMO_PASSWORD`. Después de la prueba ejecuta `docker compose -f demo/compose.yaml down --volumes`.

La solución reconstruida usa los encabezados y biblioteca de importación de MySQL 5.0.16 para Win32. El entorno actual de verificación usa MSBuild 18.11.1 y el SDK de Windows 10.0.26100.0.

Usa Developer PowerShell con las herramientas C++ v145, MFC de Win32, el SDK de Windows y el SDK cliente de MySQL para Win32.

```powershell
MSBuild gestion-calidad-operaciones.sln /m:1 /p:Configuration=Release /p:Platform=Win32 /p:MySqlSdkDir=C:\sdk\mysql-win32
```

Para comprobar la ejecución, configura una base aislada con registros ficticios y la estructura que requiere esta edición.

Los componentes archivados se atribuyen en los [avisos de terceros](THIRD-PARTY-NOTICES.md).

### Uso

Inicia la base local con credenciales ficticias nuevas. Deja la biblioteca de ejecución del SDK junto al ejecutable y abre el navegador de módulos con el operador de demostración.

### Estructura del proyecto

- `Administrador/` — formularios de operadores, permisos y entidades.
- `appt/` — parámetros compartidos de la aplicación.
- `demo/` — base local ficticia y ajustes de demostración.
- `Template/` — ventana principal y navegador de documentos.
- `vendor/` — insumos de compilación compartidos.

### Contribuir

Si propones cambios de documentación o compilación, identifica la edición archivada e incluye los pasos para repetir el resultado.

### Soporte

Si tienes dudas sobre la compilación o la demostración, abre una incidencia con el commit, la versión de la herramienta y el comando. Retira los datos privados de los registros adjuntos.

### Historia

Consulta el historial de commits para comparar esta copia y sus notas de reconstrucción con las ediciones posteriores.

### Licencia

[Licencia MIT](LICENSE).
