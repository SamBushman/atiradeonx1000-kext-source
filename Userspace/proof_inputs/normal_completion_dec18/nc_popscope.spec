# _PopScope: valid-object-graph normal-completion case (fork F, Dec 18): the global `_CurrentScope` (stock a7b7b040) points at a scope node whose next pointer (+8) is another node, so the pop executes (block 97b8a09c) and the function returns normally
type NCPOPSCOPE2 0x20
type NCPOPSCOPE 0x20
  ptr 0x8 NCPOPSCOPE2
func _PopScope
gset SRD_a7b7b040 &NCPOPSCOPE
