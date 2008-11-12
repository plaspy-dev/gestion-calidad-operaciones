# Quality and operations management / Gestión de calidad y operaciones

[English](#english) · [Español](#español)

## English

Legacy Windows application for purchase requests, quality audits and internal operations

> [!WARNING]
> Status: Legacy.

### Overview

The 2008-11-12 snapshot contains the Win32 operator workspace. The navigator opens the forms registered in this edition.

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
- Open management reviews to examine the decisions and actions recorded for the quality system.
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

### Requirements

Download the [official MySQL 5.0.16 Win32 ZIP](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) and check its SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` with `Get-FileHash`. From `mysql-5.0.16-win32/`, copy `include/` into a new client SDK directory, then copy `lib/opt/libmysql.lib` and `lib/opt/libmysql.dll` alongside `include/`. Set `MySqlSdkDir` to that directory. Copy `libmysql.dll` alongside the program before running it.

The exact Visual C++, MFC and database client versions are unknown for this snapshot. The `.vcproj` files declare format `9,00`. The `.sln` files declare format `10.00`.

### Getting started

The cut retains project descriptors such as `Administrador/Administrador.sln`, `Template/Template.sln`, `Template/Template.vcproj`, `appt/appt.sln`. Open them with the Visual C++ toolset of the edition. A complete build requires the matching shared projects, MFC headers and data-access libraries.

For any runtime check, configure an isolated database with fictional records and the database structure required by this edition.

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

### Verified local build

This edition restores the Win32 solution and its archived libraries. The
converted application metadata project uses explicit export aliases for MSVC.
The original project definition and source files remain alongside the conversion.
The Release trial confirms the fictional MySQL sign-in and the main window.
The add-in installer and its workflows require a separate Windows trial.

The converted project builds `Template/LocalStartupBuild.cpp` for local use.
It keeps archived installation and registry updates behind an explicit build flag.
The original `Template/MainFrm.cpp` stays alongside the translation unit.

The archived 32-bit Conector DLL exposes both `CUsuario3::CanWrite`
overloads. The recovered source header provides the same interfaces for
`GetPermiso`. The converted build calls those methods and uses the
permission comparison verified in the DLL. It retains the recovered header
at `compat/Usuario3-original.h`. The list control restores the archived
resize lock and applies the size update when the lock is cleared. The
original control headers and sources remain in `compat/`.

## Español

Legado · aplicación Windows para gestionar solicitudes de compra, auditorías de calidad y operaciones internas

> [!WARNING]
> Estado: legado.

### Descripción general

El corte del 2008-11-12 conserva el entorno Win32 del operador. El navegador abre los formularios registrados en esta edición.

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
- Abre revisiones por la dirección para consultar las decisiones y acciones del sistema de calidad.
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

### Requisitos

Descarga el [ZIP oficial de MySQL 5.0.16 para Win32](https://cdn.mysql.com/archives/mysql-5.0/mysql-noinstall-5.0.16-win32.zip) y comprueba su SHA-256 `7fd196125358d82817d4406b282cb95f9068723e526f29c68e1b1805130e5392` con `Get-FileHash`. Desde `mysql-5.0.16-win32/`, copia `include/` a una carpeta nueva para el SDK cliente. Copia `lib/opt/libmysql.lib` y `lib/opt/libmysql.dll` junto a `include/`. Indica esa carpeta en `MySqlSdkDir` y copia `libmysql.dll` junto al ejecutable antes de abrirlo.

Las versiones exactas de Visual C++, MFC y el cliente de base de datos son desconocidas para este corte. Los archivos `.vcproj` declaran el formato `9,00`. Las soluciones `.sln` declaran el formato `10.00`.

### Cómo empezar

El corte conserva los descriptores `Administrador/Administrador.sln`, `Template/Template.sln`, `Template/Template.vcproj`, `appt/appt.sln`. Ábrelos con las herramientas de Visual C++ de la edición. La compilación completa requiere sus proyectos compartidos, las cabeceras MFC y las bibliotecas de acceso a datos.

Para comprobar la ejecución, configura una base aislada con registros ficticios y la estructura que requiere esta edición.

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

### Compilación local verificada

Esta edición recupera la solución Win32 y sus bibliotecas archivadas. El proyecto
convertido de metadatos usa alias explícitos de exportación para MSVC. El proyecto
original y sus fuentes acompañan a la conversión. La prueba de Release confirma
el ingreso en MySQL ficticio y la ventana principal. La instalación y el recorrido
de los complementos requieren una prueba aparte en Windows.

El proyecto convertido compila `Template/LocalStartupBuild.cpp` para uso local.
La instalación y los cambios al registro de la versión de época requieren una
opción explícita de compilación. `Template/MainFrm.cpp` conserva su contenido.

La DLL archivada de Conector de 32 bits exporta las dos sobrecargas de
`CUsuario3::CanWrite`. La cabecera recuperada proporciona las mismas
interfaces de `GetPermiso`. La compilación convertida usa esos métodos y
la comparación de permisos verificada en la DLL. Conserva la cabecera en
`compat/Usuario3-original.h`. El control de listas recupera el bloqueo
archivado del ajuste de tamaño y aplica el ajuste al liberarlo. Las fuentes y
cabeceras originales quedan en `compat/`.
