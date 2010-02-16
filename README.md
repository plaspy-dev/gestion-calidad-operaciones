# Quality and operations management / Gestión de calidad y operaciones

[English](#english) · [Español](#español)

## English

Legacy Windows application for purchase requests, quality audits and internal operations

> [!WARNING]
> Status: Legacy.

### Overview

The 2010-02-16 snapshot contains the Win32 operator workspace. The navigator opens the forms registered in this edition.

### Features

- Track photocopy records from the purchases and services module.
- Review nonconformity records and their follow-up in the quality module.
- Review management indicators by department.
- Enter the survey that records the auditee’s satisfaction with an audit.
- Record and review personnel updates.
- Track staff training and its effectiveness.
- Manage the résumé records used by human resources.
- Consult job duties in the manual of functions.
- Open the audit form for a proposal.
- Enter and review cash receipts.
- Open the finance screen for payment methods.
- Configure the groups used to route correspondence.
- Access consulting contracts from the human resources module.
- Open management reviews to examine the decisions and actions recorded for the quality system.
- Review budget control records from the finance module.
- Use the correspondence views to review incoming and outgoing items and their replies.
- Review the records used to evaluate contracting options.
- Open the purchase-order forms to review the order and supplier information.
- Track incoming and outgoing correspondence and file the related responses.
- Review supplier records and evaluations before purchasing.
- Prepare purchase orders and review the supporting supplier information.
- Inspect procurement options and compare contracting records.
- Consult sales or collections forms and their financial records.
- Manage operator accounts, permissions and organization records.
- Open technical files and review the associated documents.
- Look up suppliers and record supplier evaluations.
- Review purchasing requests and the corresponding orders.
- Keep petty cash and bank movement records.
- Review accounts, invoices and supporting collection records.
- Review incoming correspondence and responses.
- Follow management indicators and committee minutes.
- Plan internal audits and review the checklists and findings.
- Follow corrective and preventive actions.
- Open payroll or personnel records available in this edition.
- Track proposals and review their feasibility.
- Review the financial planning and management registers available in this edition.

### Requirements

Download the [official MySQL 5.0.16 Win32 ZIP](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) and check its SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` with `Get-FileHash`. From `mysql-5.0.16-win32/`, copy `include/` into a new client SDK directory, then copy `lib/opt/libmysql.lib` and `lib/opt/libmysql.dll` alongside `include/`. Set `MySqlSdkDir` to that directory. Copy `libmysql.dll` alongside the program before running it.

The exact Visual C++, MFC and database client versions are unknown for this snapshot. The `.vcproj` files declare format `9,00`. The `.sln` files declare format `10.00`.

### Getting started

The cut retains project descriptors such as `Administrador/Administrador.sln`, `Administrador/Administrador.vcproj`, `Calidad/Calidad.sln`, `Calidad/Calidad.vcproj`, `CalidadComun/CalidadComun.sln`, `CalidadComun/CalidadComun.vcproj`. Open them with the Visual C++ toolset of the edition. A complete build requires the matching shared projects, MFC headers and data-access libraries.

For any runtime check, configure an isolated database with fictional records and the database structure required by this edition.

### Usage

Start the local fixture with fresh fictional credentials. Put the SDK runtime beside the built executable and open the module navigator with the demonstration operator.

### Project structure

- `Administrador/` — operator, permission and organization forms.
- `appt/` — shared application settings.
- `Calidad/` — audit and quality records.
- `ComprasYServicios/` — purchasing and supplier forms.
- `demo/` — fictional local database and demo settings.
- `Financiero/` — accounts, receipts and invoices.
- `Gerencia/` — management review and budget records.
- `PropuestasyLicitaciones/` — proposal and tender forms.
- `RealizacionDeProducto/` — production and document records.
- `RecursosHumanos/` — training, personnel and payroll forms.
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

### Recovered Win32 build

Use Visual Studio with MSVC v145, MFC and the Windows SDK. Set `MySqlSdkDir` to a compatible Win32 MySQL client SDK. From a Developer PowerShell prompt, run the command below. Keep `libmysql.dll` next to `bin/Release/Template.exe`. The local demo uses an operator account and a disposable database. The desktop client displays its available modules in the navigation panel.

```powershell
MSBuild gestion-calidad-operaciones.sln /m:1 /p:Configuration=Release /p:Platform=Win32 /p:MySqlSdkDir=C:\sdk\mysql-win32
```

For the local demo, set two separate fictional values in PowerShell and start MySQL. In the client, add `127.0.0.1:33361`, database `calidad_demo`. Sign in as `consulta_demo` using the generated demo password.

```powershell
$env:CALIDAD_DEMO_ROOT = [guid]::NewGuid().ToString('N')
$env:CALIDAD_DEMO_PASSWORD = [guid]::NewGuid().ToString('N')
docker compose -f demo/compose.yaml up -d --wait
```

Stop the test at the end with `docker compose -f demo/compose.yaml down --volumes`.

### Windows build inputs

The reconstructed build reads the VBA, Microsoft Office and Excel type libraries
from a compatible 32-bit Office installation. The converted project points to
the local Office installation. Separate Office interop translation units adjust
the archived include paths. The corresponding original sources keep their bytes.
The fictional test covers sign-in and the main window.

## Español

Legado · aplicación Windows para gestionar solicitudes de compra, auditorías de calidad y operaciones internas

> [!WARNING]
> Estado: legado.

### Descripción general

El corte del 2010-02-16 conserva el entorno Win32 del operador. El navegador abre los formularios registrados en esta edición.

### Funciones

- Registra y consulta las fotocopias desde el módulo de compras y servicios.
- Consulta las no conformidades y su seguimiento en el módulo de calidad.
- Consulta los indicadores de gestión por área.
- Diligencia la encuesta de satisfacción del auditado.
- Registra y consulta las novedades de personal.
- Registra las capacitaciones del personal y consulta su eficacia.
- Consulta y actualiza las hojas de vida que usa recursos humanos.
- Consulta las responsabilidades de los cargos en el manual de funciones.
- Abre el formulario de auditoría de una propuesta.
- Registra y consulta los recibos de caja.
- Abre la pantalla de formas de pago en el módulo financiero.
- Configura los grupos usados para organizar la correspondencia.
- Consulta los contratos de consultoría desde el módulo de recursos humanos.
- Abre revisiones por la dirección para consultar las decisiones y acciones del sistema de calidad.
- Consulta los registros de control presupuestario desde el módulo financiero.
- Usa las vistas de correspondencia para consultar los elementos recibidos y enviados junto a sus respuestas.
- Consulta los registros con que se evalúan las opciones de contratación.
- Abre los formularios de órdenes de compra para consultar la orden y los datos del proveedor.
- Sigue la correspondencia recibida y enviada y archiva las respuestas relacionadas.
- Consulta las fichas y evaluaciones de proveedores antes de comprar.
- Prepara órdenes de compra y consulta la información de respaldo del proveedor.
- Consulta las opciones de contratación y compara sus registros.
- Consulta formularios de facturación o cobro y sus datos financieros.
- Gestiona cuentas de operador, permisos y registros de entidades.
- Abre fichas técnicas y consulta sus documentos.
- Consulta proveedores y registra sus evaluaciones.
- Consulta las solicitudes de compra y sus órdenes.
- Registra caja menor y movimientos bancarios.
- Consulta cuentas, facturas y sus documentos de cobro.
- Consulta la correspondencia recibida y sus respuestas.
- Consulta indicadores de gestión y actas de comité.
- Planifica auditorías internas y consulta sus listas y hallazgos.
- Haz seguimiento a las acciones correctivas y preventivas.
- Abre los registros de nómina o personal disponibles en esta edición.
- Haz seguimiento a propuestas y revisa su factibilidad.
- Consulta los registros de planificación financiera y dirección de esta edición.

### Requisitos

Descarga el [ZIP oficial de MySQL 5.0.16 para Win32](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) y comprueba su SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` con `Get-FileHash`. Desde `mysql-5.0.16-win32/`, copia `include/` a una carpeta nueva para el SDK cliente. Copia `lib/opt/libmysql.lib` y `lib/opt/libmysql.dll` junto a `include/`. Indica esa carpeta en `MySqlSdkDir` y copia `libmysql.dll` junto al ejecutable antes de abrirlo.

Las versiones exactas de Visual C++, MFC y el cliente de base de datos son desconocidas para este corte. Los archivos `.vcproj` declaran el formato `9,00`. Las soluciones `.sln` declaran el formato `10.00`.

### Cómo empezar

El corte conserva los descriptores `Administrador/Administrador.sln`, `Administrador/Administrador.vcproj`, `Calidad/Calidad.sln`, `Calidad/Calidad.vcproj`, `CalidadComun/CalidadComun.sln`, `CalidadComun/CalidadComun.vcproj`. Ábrelos con las herramientas de Visual C++ de la edición. La compilación completa requiere sus proyectos compartidos, las cabeceras MFC y las bibliotecas de acceso a datos.

Para comprobar la ejecución, configura una base aislada con registros ficticios y la estructura que requiere esta edición.

### Uso

Inicia la base local con credenciales ficticias nuevas. Deja la biblioteca de ejecución del SDK junto al ejecutable y abre el navegador de módulos con el operador de demostración.

### Estructura del proyecto

- `Administrador/` — formularios de operadores, permisos y entidades.
- `appt/` — parámetros compartidos de la aplicación.
- `Calidad/` — registros de auditoría y calidad.
- `ComprasYServicios/` — formularios de compras y proveedores.
- `demo/` — base local ficticia y ajustes de demostración.
- `Financiero/` — cuentas, recibos y facturas.
- `Gerencia/` — revisión de dirección y registros presupuestarios.
- `PropuestasyLicitaciones/` — formularios de propuestas y licitaciones.
- `RealizacionDeProducto/` — registros de producción y documentos.
- `RecursosHumanos/` — formularios de capacitación, personal y nómina.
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

### Compilación Win32 recuperada

Usa Visual Studio con MSVC v145, MFC y el SDK de Windows. Indica el SDK cliente MySQL Win32 en `MySqlSdkDir`. Ejecuta el comando siguiente desde Developer PowerShell. Deja `libmysql.dll` junto a `bin/Release/Template.exe`. La demo local usa una cuenta de operador y una base desechable. El cliente de escritorio muestra los módulos disponibles en su navegador.

```powershell
MSBuild gestion-calidad-operaciones.sln /m:1 /p:Configuration=Release /p:Platform=Win32 /p:MySqlSdkDir=C:\sdk\mysql-win32
```

Para la demo local, genera dos valores ficticios distintos en PowerShell e inicia MySQL. En el cliente, añade `127.0.0.1:33361`, base `calidad_demo`. Ingresa como `consulta_demo` con la contraseña ficticia generada.

```powershell
$env:CALIDAD_DEMO_ROOT = [guid]::NewGuid().ToString('N')
$env:CALIDAD_DEMO_PASSWORD = [guid]::NewGuid().ToString('N')
docker compose -f demo/compose.yaml up -d --wait
```

Al terminar, retira la base ficticia con `docker compose -f demo/compose.yaml down --volumes`.

La compilación reconstruida usa las bibliotecas de tipos de VBA, Microsoft
Office y Excel de una instalación compatible de Office de 32 bits. El proyecto
convertido apunta a la instalación local. Su unidad de interoperabilidad
ajusta las rutas archivadas. Los fuentes correspondientes conservan sus bytes originales.
La prueba con datos ficticios cubre el ingreso y la ventana principal.

### Insumos de compilación en Windows

La compilación reconstruida lee las bibliotecas de tipos de VBA, Microsoft Office y Excel de una instalación de Office de 32 bits compatible. El proyecto convertido apunta a la instalación local de Office. Las unidades separadas de interoperabilidad ajustan las rutas de inclusión archivadas. Las fuentes originales correspondientes conservan sus bytes. La prueba ficticia comprueba el ingreso y la ventana principal.
