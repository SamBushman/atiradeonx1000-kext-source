# extvsGetSymbolStorageInfo (stock 530c0) directed spec (fork F, Dec 19): ctx+0x1168 = cached record (id at +8) or NULL; ctx+0x116c -> table {+4 count, +0xc -> records (0x7c each, id at +8: 5,6,7)}; symbolId picked from the ids + 99. outInfo = 0x20 node.
type ESREC 0x180
  set 0x8 5
  set 0x84 6
  set 0x100 7
  set 0x54 0x11
  set 0x5c 3
  set 0x60 4
type ESCAC 0x80
  set 0x8 5
  set 0x54 0x22
type ESOUT 0x20
type ES3T 0x20
  set 0x4 3
  ptr 0xc ESREC
type ES0T 0x20
  set 0x4 0
  ptr 0xc ESREC
type ESA 0x2000
  ptr 0x1168 ESCAC
  ptr 0x116c ES3T
type ESB 0x2000
  ptr 0x116c ES3T
type ESC 0x2000
  ptr 0x116c ES0T
type ESD 0x2000
  ptr 0x1168 ESCAC
  ptr 0x116c ES3T
func extvsGetSymbolStorageInfo
  arg 0 ptr ESA
  arg 1 pick 5
  arg 2 ptr ESOUT
func extvsGetSymbolStorageInfo
  arg 0 ptr ESB
  arg 1 pick 5 6 7 99
  arg 2 ptr ESOUT
func extvsGetSymbolStorageInfo
  arg 0 ptr ESC
  arg 1 pick 5
  arg 2 ptr ESOUT
func extvsGetSymbolStorageInfo
  arg 0 ptr ESD
  arg 1 pick 6 7 99
  arg 2 ptr ESOUT
