SET SESSION sql_mode='';
SET NAMES utf8mb4;
CREATE TABLE IF NOT EXISTS shared (

	id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
	nombre VARCHAR(255) NOT NULL,
	descripcion TEXT,
	nReservado INT,
	szReservado TEXT,
	PRIMARY KEY(id),
	INDEX name (nReservado)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS usuario (
	pkz VARCHAR(255) NOT NULL,
	titulo VARCHAR(255),
	nombre VARCHAR(255),
	apellido VARCHAR(255),
	sapellido VARCHAR(255),
	nacimiento DATE,
	sexo INT,
	nacionalidad VARCHAR(255),
	correspondencia INT,
	estado INT,
	fallecido INT,
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS residencia (
	pkz VARCHAR(255) NOT NULL,
	pais VARCHAR(255),
	departamento VARCHAR(255),
	ciudad VARCHAR(255),
	direccion VARCHAR(255),
	cpostal VARCHAR(255),
	aaereo VARCHAR(255),
	telefono VARCHAR(255),
	fax VARCHAR(255),
	email VARCHAR(255),
	email2 VARCHAR(255),
	website VARCHAR(255),
	movil VARCHAR(255),
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS empresa (
	pkz VARCHAR(255) NOT NULL,
	nombre VARCHAR(255),
	pais VARCHAR(255),
	departamento VARCHAR(255),
	ciudad VARCHAR(255),
	direccion VARCHAR(255),
	cpostal VARCHAR(255),
	aaereo VARCHAR(255),
	telefono VARCHAR(255),
	fax VARCHAR(255),
	email VARCHAR(255),
	website VARCHAR(255),
	cargo VARCHAR(255),
	tipo INT,
	jubilado INT,
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS educacion (
	pkz VARCHAR(255) NOT NULL,
	carrera VARCHAR(255),
	universidad VARCHAR(255),
	comienzob1 DATE,
	finb1 DATE,
	comienzob2 DATE,
	finb2 DATE,
	revista VARCHAR(255),
	tipo1 VARCHAR(255),
	tipo2 VARCHAR(255),
	becario INT,
	becariootra VARCHAR(255),
	area INT,
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS estudios (
	pkz VARCHAR(255) NOT NULL,
	pregrado VARCHAR(255),
	puniversidad VARCHAR(255),
	maestria VARCHAR(255),
	muniversidad VARCHAR(255),
	doctorado VARCHAR(255),
	duniversidad VARCHAR(255),
	otros VARCHAR(255),
	ouniversidad VARCHAR(255),
	postgrado VARCHAR(255),
	postuniversidad VARCHAR(255),
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS estudiosfuera (
	pkz VARCHAR(255) NOT NULL,
	pregrado VARCHAR(255),
	puniversidad VARCHAR(255),
	ppais VARCHAR(255),
	maestria VARCHAR(255),
	muniversidad VARCHAR(255),
	mpais VARCHAR(255),
	doctorado VARCHAR(255),
	duniversidad VARCHAR(255),
	dpais VARCHAR(255),
	otros VARCHAR(255),
	ouniversidad VARCHAR(255),
	opais VARCHAR(255),
	postgrado VARCHAR(255),
	postuniversidad VARCHAR(255),
	postpais VARCHAR(255),
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS seguimiento (
	pkz VARCHAR(255) NOT NULL,
	primero DATE,
	mmedio VARCHAR(255),
	segundo DATE,
	smedio VARCHAR(255),
	tercero DATE,
	tmedio VARCHAR(255),
	encuesta DATE,
	respondio VARCHAR(255),
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS gestion (
	pkz VARCHAR(255) NOT NULL,
	actualizado INT,
	actualizadopor VARCHAR(255),
	ultimaactualizacion DATETIME,
	notas TEXT,
	PRIMARY KEY(pkz)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS busqueda (
	pkz VARCHAR(255) NOT NULL,
	texto TEXT,
	PRIMARY KEY(pkz),
	FULLTEXT(pkz,texto)
) ENGINE=MyISAM;

CREATE TABLE grupo (
    id INT PRIMARY KEY AUTO_INCREMENT,
    nombre VARCHAR(120) NOT NULL,
    descripcion VARCHAR(160)
);
CREATE TABLE permisos (
    grupo INT NOT NULL,
    clase VARCHAR(80) NOT NULL,
    permiso INT NOT NULL,
    PRIMARY KEY (grupo, clase)
);
CREATE TABLE usuarios (
    id INT PRIMARY KEY AUTO_INCREMENT,
    login VARCHAR(80) NOT NULL UNIQUE,
    nombre VARCHAR(120) NOT NULL,
    descripcion VARCHAR(160),
    grupo INT NOT NULL,
    vigencia DATETIME NULL,
    expira INT DEFAULT 0,
    ucambio DATETIME NULL,
    acceso DATETIME NULL,
    autonumerico INT DEFAULT 0,
    estado INT DEFAULT 1
);
CREATE TABLE usuariosh (
    usuario INT NOT NULL,
    dia INT NOT NULL,
    entrada INT NOT NULL,
    salida INT NOT NULL,
    PRIMARY KEY (usuario, dia, entrada)
);

INSERT INTO usuario (pkz, nombre, apellido, titulo)
VALUES ('DEMO-501','Alicia','Ejemplo','Perfil ficticio');
INSERT INTO grupo (id,nombre,descripcion) VALUES (2,'Consulta demo','Grupo ficticio');
INSERT INTO permisos (grupo,clase,permiso) VALUES
  (2,'CBusquedaView',1),(2,'CEstudiosView',1),(2,'CTemplateView',1);
INSERT INTO usuarios (id,login,nombre,descripcion,grupo)
VALUES (401,'consulta_demo','Operador ficticio','0',2);
INSERT INTO shared (id,nombre,descripcion,nReservado,szReservado)
VALUES (401,'consulta_demo','0',2,'2');
INSERT INTO busqueda (pkz,texto) VALUES ('DEMO-501','Alicia Ejemplo perfil ficticio');

-- The 2012 sign-in reads usuario. Earlier editions read usuarios.
-- El ingreso de 2012 lee usuario. Las ediciones anteriores leen usuarios.
ALTER TABLE usuario ADD COLUMN id INT, ADD COLUMN login VARCHAR(80), ADD COLUMN grupo INT;
INSERT INTO usuario (pkz,nombre,estado,id,login,grupo) SELECT 'DEMO-OPERADOR',nombre,estado,id,login,grupo FROM usuarios WHERE login='consulta_demo';

-- Fictional group privileges for the Debug navigation example.
INSERT INTO permisos (grupo, clase, permiso) VALUES
    (2, 'COrdenDeCompraView', 1),
    (2, 'CAuditoriaInternaView', 1),
    (2, 'CCuentaDeCobroView', 1);

-- Fictional records for the three Win32 Debug navigation examples.
CREATE TABLE proveedores (
    id INT PRIMARY KEY, nombre VARCHAR(120), estado INT NULL, telefono VARCHAR(30), direccion VARCHAR(120)
);
INSERT INTO proveedores VALUES (31, 'Suministros Ejemplo', NULL, '+1 202 555 0143', 'Calle de Demostracion 31');
CREATE TABLE orden_de_compra (
    id VARCHAR(16) PRIMARY KEY, fecha DATETIME, proveedor INT,
    cotizacion VARCHAR(40), observaciones TEXT, subtotal DECIMAL(12,2),
    descuento DECIMAL(12,2), iva DECIMAL(12,2), total DECIMAL(12,2),
    garantia TEXT, entrega DATETIME, aprobado INT
);
INSERT INTO orden_de_compra VALUES
    ('781001', '2012-06-05 08:30:00', 31, 'COT-DEMO-007', 'Compra ficticia de material de oficina',
     100.00, 0.00, 19.00, 119.00, 'Garantia ficticia de 30 dias', '2012-06-07 08:00:00', 0);
CREATE TABLE descripcion_orden_de_compra (
    id INT PRIMARY KEY, orden_de_compra VARCHAR(16), cantidad DECIMAL(12,2),
    concepto VARCHAR(140), vrunitario DECIMAL(12,2)
);
INSERT INTO descripcion_orden_de_compra VALUES (901, '781001', 2, 'Papel para archivo', 50.00);
CREATE TABLE orden_de_compra_archivo (id INT PRIMARY KEY, orden_de_compra VARCHAR(16), nombre VARCHAR(150));

CREATE TABLE auditoria_interna_calidad (
    id VARCHAR(16) PRIMARY KEY, fecha DATETIME, criterios TEXT, objetivos TEXT,
    documentos TEXT, alcance TEXT
);
INSERT INTO auditoria_interna_calidad VALUES
    ('781002', '2012-06-06 09:00:00', 'Plazos de archivo', 'Revisar expedientes de demostracion',
     'Lista ficticia de cotejo', 'Archivo de demostracion');
CREATE TABLE itinerario_auditoria_interna_calidad (
    id INT PRIMARY KEY, auditoria VARCHAR(16), inicio DATETIME, lugar VARCHAR(80),
    actividad VARCHAR(140), temas VARCHAR(140), participantes VARCHAR(140), auditor VARCHAR(100), duracion VARCHAR(30)
);
INSERT INTO itinerario_auditoria_interna_calidad VALUES
    (902, '781002', '2012-06-06 09:00:00', 'Sala Ejemplo', 'Revisar los registros ficticios',
     'Archivo', 'Equipo Ejemplo', 'Alicia Ejemplo', '45 min');

CREATE TABLE entidades (id INT PRIMARY KEY, nombre VARCHAR(140), nit VARCHAR(40));
INSERT INTO entidades VALUES (77, 'Entidad Ejemplo', 'NIT-DEMO-77');
INSERT INTO shared (id, nombre) VALUES (431, 'Unidad ficticia');
CREATE TABLE contratos (id INT PRIMARY KEY, unidad BIGINT UNSIGNED, cliente INT, ano INT, estado INT NULL);
INSERT INTO contratos VALUES (431, 431, 77, 2012, NULL);
CREATE TABLE cuenta_de_cobro (
    id VARCHAR(16) PRIMARY KEY, consecutivo VARCHAR(16), fecha DATETIME,
    tipo VARCHAR(50) NULL, subtotal DECIMAL(12,2), contrato INT, total DECIMAL(12,2), observaciones TEXT
);
INSERT INTO cuenta_de_cobro VALUES
    ('781003', '781003', '2012-06-07 16:00:00', NULL, 120.00, 431, 120.00, 'Cobro ficticio de una visita');
CREATE TABLE cuenta_de_cobro_items (id INT PRIMARY KEY, cuenta VARCHAR(16), concepto VARCHAR(140), valor DECIMAL(12,2));
INSERT INTO cuenta_de_cobro_items VALUES (903, '781003', 'Visita de demostracion', 120.00);
