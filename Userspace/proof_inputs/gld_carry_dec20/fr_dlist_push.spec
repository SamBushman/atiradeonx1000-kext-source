# DList__pushBack (stock 193f64 / head 1acef0) and DList__pushFront (193f94 / 1ae614): (list, node) -> node. pushBack = insertBefore(node, list+0xc): reads *(list+0x10) (prev of the sentinel; guard `prev != 0` writes prev+8); pushFront = insertAfter(node, list): reads *(list+8) (next; guard `next != 0` writes next+4). Both guard arms by ptr PCT 50 on the field.
type DL_NODE 0x40
type DL_LIST 0x40
  ptr 0x8 DL_NODE 50
  ptr 0x10 DL_NODE 50
func DList__pushBack
  arg 0 ptr DL_LIST
  arg 1 ptr DL_NODE
func DList__pushFront
  arg 0 ptr DL_LIST
  arg 1 ptr DL_NODE
