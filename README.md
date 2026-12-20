# Alerta de proximidade e ruído

Abra [Alerta.ino](Alerta/Alerta.ino) na IDE do Arduino. A placa de referência para a compilação é o Arduino Uno. O arquivo historico-comentado.txt preserva a explicação da versão antiga, que interrompia as leituras durante os avisos.

| Componente | Pino |
|---|---|
| Ultrassom TRIG e ECHO | D5 e D6 |
| Buzzers | D9 e D13 |
| LED | D11 |
| Sensor de som | A0 |

A leitura ocorre a cada 100 ms, com até 25 ms de espera pelo eco. Entre 2 e 30 cm, o obstáculo tem prioridade sobre o alarme sonoro. De 50 a 69 na entrada analógica, o alarme intercala bipes. A partir de 70, a luz permanece acesa por cinco segundos após a última leitura alta. Os valores analógicos dependem da calibração do módulo.

## Verificação

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli compile --fqbn arduino:avr:uno Alerta
g++ -std=c++11 test/avisos.cpp -o /tmp/avisos && /tmp/avisos
```

A simulação injeta leituras e tempos na lógica dos avisos. Na bancada, acompanhe o monitor serial a 9600 baud. Ative o LED com som e aproxime um objeto a 20 cm durante o aviso. Verifique se as leituras continuam e o bipe começa antes de a luz apagar. A validação física e a calibração continuam necessárias.
