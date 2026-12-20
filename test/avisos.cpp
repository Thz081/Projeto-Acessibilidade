#include <cassert>
#include "../Alerta/Avisos.h"

int main() {
  Avisos a;
  a.atualizar(0, 100, 70);
  assert(a.luz && !a.bipe);
  a.atualizar(100, 20, 0);
  assert(a.luz && a.bipe);
  a.atualizar(150, 20, 0);
  assert(a.luz && !a.bipe);
  a.atualizar(4999, 0, 0);
  assert(a.luz && !a.bipe);
  a.atualizar(5000, 0, 0);
  assert(!a.luz);
  a.atualizar(6000, 31, 50);
  assert(a.alarme && a.bipe);
  a.atualizar(6060, 30, 50);
  assert(!a.alarme && a.bipe);
  a.atualizar(UINT32_MAX - 100, 0, 70);
  a.atualizar(0, 0, 0);
  assert(a.luz);
  a.atualizar(4900, 0, 0);
  assert(!a.luz);
}
