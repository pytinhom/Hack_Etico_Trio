CREATE TABLE servidores (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	ip TEXT NOT NULL
);

CREATE TABLE portas (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	servidor_id INTEGER NOT NULL,
	numero INTEGER NOT NULL,
	estado VARCHAR(25),
	FOREIGN KEY (servidor_id) REFERENCES servidores(id)
);

CREATE TABLE arquivos (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	servidor_id INTEGER NOT NULL,
	nome VARCHAR(50),
	conteudo TEXT NOT NULL,
	FOREIGN KEY (servidor_id) REFERENCES servidores(id)
);

SELECT * FROM servidores
SELECT * FROM portas
SELECT * FROM arquivos

INSERT INTO servidores VALUES (1, '10.0.0.5');

INSERT INTO portas VALUES (1, 1, 22, 'FECHADA');
INSERT INTO portas VALUES (2, 1, 80, 'FILTRADA');
INSERT INTO portas VALUES (3, 1, 443, 'FECHADA');	
INSERT INTO portas VALUES (4, 1, 8080, 'ABERTA');

INSERT INTO arquivos VALUES (1, 1, 'bilhete.txt', 'Senha: 1972');
INSERT INTO arquivos VALUES (2, 1, 'nucleo.sys', 'Use dasativar [senha]');