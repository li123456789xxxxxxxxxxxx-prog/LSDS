# LSDS

![LSDS - Automação de Lâmpadas](lsds.svg)

Projeto de automação de lâmpadas do Leilson.

## Robo LSDS (ESP8266)

O arquivo `robo_lsds.ino` é o código do LSDS, feito com ESP8266. A ideia inicial era um robô de automação, mas o projeto virou automação de lâmpadas — ficou só o rostinho no controle.

### Como funciona

1. O ESP8266 cria a própria rede Wi-Fi, chamada **Robo_LSDS** (não precisa de internet nem de roteador).
2. Você conecta o celular nessa rede Wi-Fi.
3. Abre o painel web no navegador (endereço padrão do ESP8266 em modo Access Point: `192.168.4.1`).
4. No controle aparece um rostinho, com dois olhinhos coloridos que piscam e mudam de cor, e uma boquinha. Por ele você liga e desliga:
   - LED azul interno (GPIO2 / D4)
   - 5 lâmpadas/relés nos pinos D2, D1, D6, D5 e D7
5. Os botões respondem na hora, sem recarregar a página (AJAX).

### Pinos

| Saída | Pino |
|---|---|
| LED azul interno | GPIO2 (D4) |
| Relé / Lâmpada 1 | GPIO4 (D2) |
| Relé / Lâmpada 2 | GPIO5 (D1) |
| Relé / Lâmpada 3 | GPIO12 (D6) |
| Relé / Lâmpada 4 | GPIO14 (D5) |
| Relé / Lâmpada 5 | GPIO13 (D7) |
