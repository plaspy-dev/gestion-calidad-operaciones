# Quality and operations management / Gestión de calidad y operaciones

[English](#english) · [Español](#español)

## English

Legacy Windows application for purchase requests, quality audits and internal operations

> [!WARNING]
> Status: Legacy.

### Overview

This desktop suite gives purchasing, quality and finance teams a shared place to review the records used in their daily work. The desktop shell opens the modules available to the signed-in operator.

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
- Follow a purchase request from the initial list of items to the related purchase order.
- Review procedures, measures and audit checklists in the quality module.
- Find accounts payable and receivable, contracts and budgets in the finance module.

### Requirements

Download the [official MySQL 5.0.16 Win32 ZIP](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) and check its SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` with `Get-FileHash`. From `mysql-5.0.16-win32/`, copy `include/` into a new client SDK directory, then copy `lib/opt/libmysql.lib` and `lib/opt/libmysql.dll` alongside `include/`. Set `MySqlSdkDir` to that directory. Copy `libmysql.dll` alongside the program before running it.

The verified edition builds on Windows with MSBuild, MSVC v145, MFC, the Windows SDK and the Win32 MySQL client SDK 5.0.16. Docker with Compose runs the disposable MySQL fixture.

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

### Usage

Place `libmysql.dll` beside `bin/Release/Template.exe` and open the program. Add `127.0.0.1:33361` as the server and `calidad_demo` as the database. Sign in as `consulta_demo` with the value of `CALIDAD_DEMO_PASSWORD`. The test verifies the desktop shell and its MySQL queries. Retire the fixture with `docker compose -f demo/compose.yaml down --volumes`.

### Verification

The navigation and record captures below were made in the 2026 privacy reconstruction with a fictional operator and fictional records.

![Sign-in window followed by the module navigator](docs/media/ingreso-y-modulos.gif)

![Module navigator after the fictional operator signs in](docs/media/navegacion.png)

The builds on 20 November 2026 used Windows 11 build 26300, MSBuild 18.11.1.51303, Visual C++ 14.51.36231 with MFC, Windows SDK 10.0.26100.0, and the Win32 MySQL 5.0.16 client. Docker 29.9.2 ran the disposable database. The restored 2012 edition compiled and reached the fictional account lookup. Its main window still requires verification. Earlier Win32 editions opened their navigator.

The test ran on 20 November 2026 with Windows 11 Pro build 26300 and MSBuild 18.11.1.

The local example verifies compilation, operator sign-in and navigation loading. Creating purchase orders, recording audits and posting financial transactions require separate module tests.  The restored 2012 solution includes the later suite of modules and has its own verification record.

### Project structure

`Template/` contains the Windows shell. `Administrador/` manages user access. `ComprasYServicios/`, `Calidad/` and `Financiero/` hold the purchasing, quality and financial modules. `appt/` contains application configuration and `comun/` contains shared code. `CalidadComun/` holds shared quality controls. `Gerencia/`, `PropuestasyLicitaciones/`, `RealizacionDeProducto/` and `RecursosHumanos/` hold management, tender, production and personnel modules. The verified commit includes the top-level solution and `demo/`.

### History

The archived cuts retain their recovered Git dates. The 2026 reconstruction adds the restored project definitions and documents the isolated example where the matching sources are available.

### Contributing

In a local checkout, include the exact commit, the module, and steps to reproduce a problem with fictional records.

### Support

Use the repository issues to report a build or runtime problem.

### License

The application's own code uses the [MIT license](LICENSE). Included third-party components retain their original notices.

---

## Español

Legado · aplicación Windows para gestionar solicitudes de compra, auditorías de calidad y operaciones internas

> [!WARNING]
> Estado: legado.

### Descripción general

La aplicación de escritorio reúne los registros que usan a diario los equipos de compras, calidad y finanzas. La ventana principal abre los módulos habilitados para cada operador.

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
- Sigue una solicitud de compra desde la lista inicial de artículos hasta la orden correspondiente.
- Consulta procedimientos, indicadores y listas para las auditorías de calidad.
- Encuentra cuentas por pagar y cobrar, contratos y presupuestos en el módulo financiero.

### Requisitos

Descarga el [ZIP oficial de MySQL 5.0.16 para Win32](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) y comprueba su SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` con `Get-FileHash`. Desde `mysql-5.0.16-win32/`, copia `include/` a una carpeta nueva para el SDK cliente. Copia `lib/opt/libmysql.lib` y `lib/opt/libmysql.dll` junto a `include/`. Indica esa carpeta en `MySqlSdkDir` y copia `libmysql.dll` junto al ejecutable antes de abrirlo.

La edición verificada compila en Windows con MSBuild, MSVC v145, MFC, el SDK de Windows y el SDK cliente MySQL Win32 5.0.16. Docker con Compose levanta la base desechable.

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

### Uso

Copia `libmysql.dll` junto a `bin/Release/Template.exe` y abre el programa. Añade `127.0.0.1:33361` como servidor y `calidad_demo` como base. Ingresa como `consulta_demo` con el valor de `CALIDAD_DEMO_PASSWORD`. La prueba verifica la ventana principal y sus consultas a MySQL. Retira la base con `docker compose -f demo/compose.yaml down --volumes`.

### Verificación

Las capturas del navegador y de los registros se tomaron en la reconstrucción de privacidad de 2026 con un operador y datos ficticios.

![Ventana de ingreso seguida del navegador de módulos](docs/media/ingreso-y-modulos.gif)

![Navegador de módulos después de ingresar como operador ficticio](docs/media/navegacion.png)

Las compilaciones del 20 de noviembre de 2026 usaron Windows 11, compilación 26300, MSBuild 18.11.1.51303, Visual C++ 14.51.36231 con MFC, SDK de Windows 10.0.26100.0 y cliente MySQL Win32 5.0.16. Docker 29.9.2 ejecutó la base desechable. La edición recuperada de 2012 compiló y llegó a la consulta de la cuenta ficticia. Su ventana principal sigue pendiente de verificación. Ediciones Win32 anteriores abrieron el navegador.

La prueba se ejecutó el 20 de noviembre de 2026 con Windows 11 Pro, compilación 26300, y MSBuild 18.11.1.

El ejemplo local comprueba la compilación, el ingreso del operador y la carga del navegador de módulos. Crear órdenes de compra, registrar auditorías y contabilizar transacciones requiere pruebas de cada módulo. Los fotogramas reales de abajo corresponden a la edición verificada de 2008. La solución de 2012 reúne los módulos posteriores y tiene su registro de verificación por separado.

### Estructura del proyecto

`Template/` contiene la ventana principal de Windows. `Administrador/` gestiona el acceso de usuarios. `ComprasYServicios/`, `Calidad/` y `Financiero/` reúnen los módulos de compras, calidad y finanzas. `appt/` guarda la configuración y `comun/` el código compartido. `CalidadComun/` reúne controles comunes. `Gerencia/`, `PropuestasyLicitaciones/`, `RealizacionDeProducto/` y `RecursosHumanos/` reúnen los módulos de dirección, licitaciones, producción y personal. El commit verificado incluye la solución principal y `demo/`.

### Historia

Los cortes archivados conservan sus fechas de Git recuperadas. La reconstrucción de 2026 incorpora proyectos restaurados y documenta el ejemplo aislado donde se conservan las fuentes correspondientes.

### Contribuir

En una copia local, indica el commit, el módulo y los pasos para reproducir el problema con registros ficticios.

### Soporte

Usa los issues del repositorio para informar de un problema de compilación o ejecución.

### Licencia

El código propio usa la [licencia MIT](LICENSE). Los componentes de terceros conservan sus avisos originales.
