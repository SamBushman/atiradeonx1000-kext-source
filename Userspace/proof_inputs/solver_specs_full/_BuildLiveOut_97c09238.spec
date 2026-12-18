# _BuildLiveOut block 97c09238: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__BuildLiveOut_97c09238_N0 0x20
  set 0x18 0xc2c2c2c2
type SR__BuildLiveOut_97c09238_N1 0x260
  ptr 0x0 SR__BuildLiveOut_97c09238_N0
  set 0x4 0xc2c2c2c2
  set 0x8 0xc2c2c2c2
type SR__BuildLiveOut_97c09238_N2 0x400
  set 0x10 0x400000
  ptr 0x14 SR__BuildLiveOut_97c09238_N1
  set 0x18 0xc2c2c2c2
type SR__BuildLiveOut_97c09238_N3 0x40
  set 0x4 0x20000000
  ptr 0x8 SR__BuildLiveOut_97c09238_N2
func _BuildLiveOut
  arg 0 ptr SR__BuildLiveOut_97c09238_N3
