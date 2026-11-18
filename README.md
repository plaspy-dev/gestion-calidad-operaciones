# Gestión de calidad y operaciones / Quality and operations management

[English](#english) · [Español](#español)

[Español](#español) · [English](#english)

## English

Legacy Windows application for purchase requests, quality audits and internal operations

> [!WARNING]
> Status: Legacy.

### Overview

The operator uses the Win32 navigator to open this edition’s records.

### Usage

Start the fictional MySQL demo and use the operator’s module navigator.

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
- Open the register of requests, complaints and claims.
- Access consulting contracts from the human resources module.
- Open management reviews to examine the decisions and actions recorded for the quality system.
- Review budget control records from the finance module.
- Open the project plan and work with the accompanying project records.
- Use the correspondence views to review incoming and outgoing items and their replies.
- Review the records used to evaluate contracting options.
- Open the purchase-order forms to review the order and supplier information.
- Track incoming and outgoing correspondence and file the related responses.
- Review supplier records and evaluations before purchasing.
- Prepare purchase orders and review the supporting supplier information.
- Inspect procurement options and compare contracting records.
- Open project plans to review the activities and their supporting information.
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

### What you can do

- Review purchase requisitions and orders in the purchasing module.
- Review quality documents, procedures, performance indicators, and audit checklists.
- Explore payables, receivables, contracts, and budget controls.

### Example

Follow a fictional request for five filing cabinets from requisition to purchase order. See what information each screen requires.

### Requirements

Download the [official MySQL 5.0.16 Win32 ZIP](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) and check its SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` with `Get-FileHash`. From `mysql-5.0.16-win32/`, copy `include/` into a new client SDK directory, then copy `lib/opt/libmysql.lib` and `lib/opt/libmysql.dll` alongside `include/`. Set `MySqlSdkDir` to that directory. Copy `libmysql.dll` alongside the program before running it.

The exact Visual C++, MFC and database client versions are unknown for this snapshot. The `.vcproj` files declare format `9,00`. The `.sln` files declare format `10.00`.

### Getting started

Build the recovered 2012 edition from this checkout. From Developer PowerShell, point `MySqlSdkDir` at the installed Win32 client SDK and build the solution. The shared reporting module also uses the Excel and VBA type libraries from an installed copy of Microsoft Office.

```powershell
MSBuild gestion-calidad-operaciones.sln /m:1 /p:Configuration=Release /p:Platform=Win32 /p:MySqlSdkDir=C:\sdk\mysql-win32
```

Create two separate fictional database credentials and start the fixture.

```powershell
$env:CALIDAD_DEMO_ROOT = [guid]::NewGuid().ToString('N')
$env:CALIDAD_DEMO_PASSWORD = [guid]::NewGuid().ToString('N')
docker compose -f demo/compose.yaml up -d --wait
```

The converted project builds two separate ribbon compatibility files for MSVC. The original ribbon sources remain alongside them.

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

### Verification

The navigation and record captures below were made in the 2026 privacy reconstruction with a fictional operator and fictional records.

![Sign-in window followed by the module navigator](docs/media/ingreso-y-modulos.gif)

![Module navigator after the fictional operator signs in](docs/media/navegacion.png)

## Español

Legado · aplicación Windows para gestionar solicitudes de compra, auditorías de calidad y operaciones internas

> [!WARNING]
> Estado: legado.

### Descripción general

El operador abre los registros de esta edición desde el navegador Win32.

### Uso

Inicia la demo de MySQL ficticia y usa el navegador de módulos del operador.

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
- Abre el registro de peticiones, quejas y reclamos (PQR).
- Consulta los contratos de consultoría desde el módulo de recursos humanos.
- Abre revisiones por la dirección para consultar las decisiones y acciones del sistema de calidad.
- Consulta los registros de control presupuestario desde el módulo financiero.
- Abre el plan del proyecto y trabaja con sus registros asociados.
- Usa las vistas de correspondencia para consultar los elementos recibidos y enviados junto a sus respuestas.
- Consulta los registros con que se evalúan las opciones de contratación.
- Abre los formularios de órdenes de compra para consultar la orden y los datos del proveedor.
- Sigue la correspondencia recibida y enviada y archiva las respuestas relacionadas.
- Consulta las fichas y evaluaciones de proveedores antes de comprar.
- Prepara órdenes de compra y consulta la información de respaldo del proveedor.
- Consulta las opciones de contratación y compara sus registros.
- Abre los planes de proyecto para consultar las actividades y sus datos de respaldo.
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

### Qué puedes hacer

- Consulta requisiciones y órdenes de compra desde el módulo de compras.
- Consulta documentos, procedimientos, indicadores y listas de auditoría.
- Explora cuentas por pagar y cobrar, contratos y controles de presupuesto.

### Ejemplo

Sigue la solicitud ficticia de cinco archivadores desde una requisición hasta la orden de compra. Consulta qué información requiere cada pantalla.

### Requisitos

Descarga el [ZIP oficial de MySQL 5.0.16 para Win32](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) y comprueba su SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` con `Get-FileHash`. Desde `mysql-5.0.16-win32/`, copia `include/` a una carpeta nueva para el SDK cliente. Copia `lib/opt/libmysql.lib` y `lib/opt/libmysql.dll` junto a `include/`. Indica esa carpeta en `MySqlSdkDir` y copia `libmysql.dll` junto al ejecutable antes de abrirlo.

Las versiones exactas de Visual C++, MFC y el cliente de base de datos son desconocidas para este corte. Los archivos `.vcproj` declaran el formato `9,00`. Las soluciones `.sln` declaran el formato `10.00`.

### Cómo empezar

Compila la edición de 2012 recuperada en esta copia. En Developer PowerShell, indica en `MySqlSdkDir` el SDK cliente Win32 instalado y compila la solución. El módulo compartido de informes también utiliza las bibliotecas de tipos de Excel y VBA de una instalación de Microsoft Office.

```powershell
MSBuild gestion-calidad-operaciones.sln /m:1 /p:Configuration=Release /p:Platform=Win32 /p:MySqlSdkDir=C:\sdk\mysql-win32
```

Genera dos credenciales ficticias distintas y arranca la base de prueba.

```powershell
$env:CALIDAD_DEMO_ROOT = [guid]::NewGuid().ToString('N')
$env:CALIDAD_DEMO_PASSWORD = [guid]::NewGuid().ToString('N')
docker compose -f demo/compose.yaml up -d --wait
```

El proyecto convertido compila dos archivos de compatibilidad de la cinta para MSVC. Las fuentes originales de la cinta se conservan junto a ellos.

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

### Verificación

Las capturas del navegador y de los registros se tomaron en la reconstrucción de privacidad de 2026 con un operador y datos ficticios.

![Ventana de ingreso seguida del navegador de módulos](docs/media/ingreso-y-modulos.gif)

![Navegador de módulos después de ingresar como operador ficticio](docs/media/navegacion.png)
