/* pass12_gate.c - SQUELETTE NON VERIFIE - Pass 12 */
enum { CMD_MIN = -1000, CMD_MAX = 1000, VEL_MIN = -100, VEL_MAX = 100, SPECTRAL_MAX = 1000 };

/*@ predicate in_domain(integer cmd, integer vel, integer spectral) =
      CMD_MIN <= cmd <= CMD_MAX && VEL_MIN <= vel <= VEL_MAX
      && 0 <= spectral <= SPECTRAL_MAX;
*/

/*@ assigns \nothing;
    behavior accept:
      assumes in_domain(cmd, vel, spectral);
      ensures \result == 1;
    behavior abstain:
      assumes !in_domain(cmd, vel, spectral);
      ensures \result == 0;
    complete behaviors;
    disjoint behaviors;
*/
int gate_command(int cmd, int vel, int spectral) {
  if (cmd < CMD_MIN || cmd > CMD_MAX) return 0;
  if (vel < VEL_MIN || vel > VEL_MAX) return 0;
  if (spectral < 0 || spectral > SPECTRAL_MAX) return 0;
  return 1;
}

/*@ requires cmd_ptr == \null || \valid_read(cmd_ptr);
    assigns \nothing;
    behavior null_ptr:
      assumes cmd_ptr == \null;
      ensures \result == 0;
    behavior non_null:
      assumes cmd_ptr != \null;
      ensures \result == 1 <==> in_domain(*cmd_ptr, vel, spectral);
    complete behaviors;
    disjoint behaviors;
*/
int tool_bus_check(const int *cmd_ptr, int vel, int spectral) {
  if (cmd_ptr == 0) return 0;
  return gate_command(*cmd_ptr, vel, spectral);
}
