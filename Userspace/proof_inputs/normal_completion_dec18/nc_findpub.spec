# __si_class_type_info::__do_find_public_src: valid-object-graph normal-completion case (fork F, Dec 18): this == src_type (the same shared type_info node, so type_info::operator== answers true without touching the name strings) and obj_ptr == src_ptr (the same shared object node), so block 97c18430 runs and the function returns 6 (public_path)
type NCTINFO 0x20 share
type NCOBJ 0x20 share
func __ZNK10__cxxabiv120__si_class_type_info20__do_find_public_srcEiPKvPKNS_17__class_type_infoES2_
  arg 0 ptr NCTINFO
  arg 1 pick 0x0
  arg 2 ptr NCOBJ
  arg 3 ptr NCTINFO
  arg 4 ptr NCOBJ
