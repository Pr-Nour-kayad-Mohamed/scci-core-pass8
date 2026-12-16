#include <stdio.h>
// Copie-colle ici le corps de gate_command du MUTANT, sans les annotations
int gate_command(int cmd, int vel, int spectral) {
  // ... colle le code du MUTANT ...
  return 1;
}
int main() {
  int r = gate_command(0, 0, -5);
  printf("gate(0,0,-5) = %d (attendu 0 = abstention)\n", r);
  if (r == 1) printf("BUG CONFIRME : mutant accepte hors-domaine\n");
  else printf("OK : mutant rejette\n");
  return 0;
}
