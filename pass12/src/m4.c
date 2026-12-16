enum { CMD_MIN = -1000, CMD_MAX = 1000, VEL_MIN = -100, VEL_MAX = 100, SPECTRAL_MAX = 1000 };

/*@ predicate in_domain(integer cmd, integer vel, integer spectral) =
      CMD_MIN <= cmd <= CMD_MAX && VEL_MIN <= vel <= VEL_MAX
      && 0 <= spectral <= SPECTRAL_MAX;
*/

/*@ assigns \nothing;
    ensures \result == 1 <==> in_domain(cmd, vel, spectral);
    ensures \result == 0 <==> !in_domain(cmd, vel, spectral);
*/
int gate_command(int cmd, int vel, int spectral) {
  if (cmd < CMD_MIN || cmd > CMD_MAX) return 0;
  if (vel < VEL_MIN || vel > VEL_MAX) return 0;
  if (spectral < 0 || spectral > SPECTRAL_MAX + 1) return 0;
  return 1;
}
