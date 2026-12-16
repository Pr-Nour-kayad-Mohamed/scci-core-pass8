=== PASS12 STEP2 - 25/25 ===
2026-12-15T09:18:16Z
Linux localhost 6.17.0-PRoot-Distro #1 SMP PREEMPT_DYNAMIC Fri, 10 Oct 2025 00:00:00 +0000 aarch64 aarch64 aarch64 GNU/Linux
v2.6.2
33.0 (Arsenic)
d7778d4a64b6388b2762496e288383deb081e7e7de6b3e02b556e4d383f5fcb5  pass12_gate.c
[kernel] Parsing pass12_gate.c (with preprocessing)
[wp] Running WP plugin...
[wp] Warning: Skipped RTE guards: unaligned pointers (\aligned not supported)
[wp] Warning: Skipped RTE guards: invalid function pointer calls (\valid_function not supported)
[rte:annot] annotating function gate_command
[rte:annot] annotating function tool_bus_check
[wp] 23 goals scheduled
[wp] Proved goals:   25 / 25
  Terminating:       1
  Unreachable:       1
  Qed:              20 (13ms-16ms-231ms)
  Alt-Ergo 2.6.2:    3 (63ms-93ms)
V2 original:
V2 mutant:
23b4400ff42eebe7f43f7f77c9f029e43cc7d1a17de23749fa00c71f13dbdc46  pass12_gate_v2.c
c0f2d2c8eb18f4d3ce35ccb00603f1293e5f2e07e0e2be31a862879c4f909dbe  pass12_gate_MUTANT.c
0c424e71cd09ee454e2893cdb1e4537976f818cbef0166a37f47ad4facf32ed0  pass12_gate_v2_MUTANT.c
1fd76d27eaa8968298b21206ca4e11f3ba1631ff95e44de8353448f2a106478d  ../logs/pass12_gate_v2.log
6b13a2fbd9b10e2706dbf198e2ff84030d019ac531a64d6be5ea0ebb120b3d4f  ../logs/pass12_gate_v2_MUTANT.log
../logs/pass12_gate_v2.log:[wp] Proved goals:   11 / 11
../logs/pass12_gate_v2_MUTANT.log:[wp] Proved goals:    8 / 10
../logs/m1.log:[wp] Proved goals:    8 / 10
../logs/m2.log:[wp] Proved goals:    8 / 10
../logs/m3.log:[wp] Proved goals:    9 / 11
../logs/m4.log:[wp] Proved goals:    9 / 11
../logs/m5.log:[wp] Proved goals:    9 / 11
../logs/m6.log:[wp] Proved goals:    9 / 11
NOTE 2026-12-16: entrees 'V2 original:' et 'V2 mutant:' vides (fichier absent alors). Resultats valides: lignes grep -H plus bas.
dbcfed75e2d10e16a87070b6efa6c37f7a973903a21eb065070198a61dab9169  m1.c
50a1335db7853bcbe47dc0bea93f392662343038688df3ff83c6a45f43bc0f3d  m2.c
65c6ded3d548014fe2bef347325e8fe4a7a166aa7794bacaf941ac2a67f9e5a7  m3.c
a16cd9182262b090ceb7b31f11b6b172c93da3d789bb59e7ba40904c8e805719  m4.c
c8505df7a9ca031dae2c19c336cbbf24049b949ce138a9f856d2d6f02d736236  m5.c
188b11c2859a57040e533fb8006818a240beb3b3fd8f76096410bdac7d86eb68  m6.c
177c695497ae249c20c0f2a9c847258c8d6da71682d491a5848ab95968cdeae6  test_mutant.c
fead90fd80034b9b9ad4b162f95cbd9fd6ab8bcb502ca9e7bf5cf35332a18f2d  ../logs/m1.log
77ba86b43a307b2bfe6ec752d92f9933fe53fea4751969593dd6b5b134a56330  ../logs/m2.log
5a38ab073e4a47dff9f617bc60ffa6ba6ce3310d4ac4d6dd87e543f6323ca886  ../logs/m3.log
298cad78e7b0758ffb73cb2944b7513ce72df6206d1ddcdb1de8826152875052  ../logs/m4.log
8c3b8c1df75602fb41a08fb847787fd0a194d18ff1ca257b74069719638a5315  ../logs/m5.log
e7dce479d4c5ecb778c6c133695801fcbc97462d586276b7b8ca7e1599ed0b88  ../logs/m6.log
ff5b67b1f099aac70435d644bf539160c8e0f6754364dff951900f2ff45b0645  ../logs/pass12_gate_MUTANT.log
../logs/m1_steps1M.log:[wp] Proved goals:    8 / 10
../logs/m2_steps1M.log:[wp] Proved goals:    8 / 10
../logs/m3_steps1M.log:[wp] Proved goals:    9 / 11
../logs/m4_steps1M.log:[wp] Proved goals:    9 / 11
../logs/m5_steps1M.log:[wp] Proved goals:    9 / 11
../logs/m6_steps1M.log:[wp] Proved goals:    9 / 11
../logs/pass12_gate_v2_MUTANT_steps1M.log:[wp] Proved goals:    8 / 10
7d0dec5d65d6d3200029a7a6a6540ba9b32716cda8ba1404a72ce1dad33e0148  ../logs/m1_steps1M.log
fce63274fd4aa74bc78c5d0074c0b6c76e1fcdbfb0ef8ce8acf77c612cb24bd3  ../logs/m2_steps1M.log
a9e1497e8a6f21be86019cb4932ca55635b12c96c2526fcb87fb4a9438d659eb  ../logs/m3_steps1M.log
b033c0a9f172a85fa718531951725ce6a3656c7aa370322ddcaf9bd86a3d71da  ../logs/m4_steps1M.log
05f8c8d68a3ce2209bae4699f542f532a8eb141054db99c85cc146b7b0806503  ../logs/m5_steps1M.log
a4063018a99d78a40999fd4195ef5504123bc52411f3bfd054e13aaec7a6ba48  ../logs/m6_steps1M.log
78d551ca2587c3b73dd1b709071c5f058233c24f65b9c6fa4f6ec78db37aa840  ../logs/pass12_gate_v2_MUTANT_steps1M.log
6664b970ad38dee5da2a6894978f9275d1bc9eb13d24c25f8dae399b1659cdb9  /root/pass12_work/inventory_pass12_real.json
