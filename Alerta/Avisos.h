#pragma once
#include <stdint.h>

struct Avisos {
  bool luz = false;
  bool bipe = false;
  uint32_t ultimoRuido = 0;
  uint32_t inicioBipe = 0;
  uint32_t inicioAlarme = 0;
  bool alarme = false;
  bool obstaculo = false;

  void atualizar(uint32_t agora, int cm, int som) {
    if (som >= 70) {
      ultimoRuido = agora;
      luz = true;
    } else if (agora - ultimoRuido >= 5000) {
      luz = false;
    }

    // A proximidade tem prioridade mesmo durante os cinco segundos do aviso.
    const bool perto = cm >= 2 && cm <= 30;
    if (perto) {
      if (!obstaculo) inicioBipe = agora;
      alarme = false;
      const uint32_t pausa = 50 + (cm - 1) * 250 / 29;
      if (agora - inicioBipe >= 50 + pausa) inicioBipe = agora;
      bipe = agora - inicioBipe < 50;
    } else {
      if (alarme && agora - inicioAlarme >= 5000) alarme = false;
      if (!alarme && som >= 50 && som < 70) {
        alarme = true;
        inicioAlarme = agora;
      }
      bipe = alarme && (agora - inicioAlarme) % 100 < 50;
    }
    obstaculo = perto;
  }
};
