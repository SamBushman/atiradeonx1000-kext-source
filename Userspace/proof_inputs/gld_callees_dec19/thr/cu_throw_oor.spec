# std::__throw_out_of_range(const char*) (stock 97c12fb0, noreturn), imp row (fork F, Dec 18): the throw is the defined terminal event. malloc (the std::string rep inside the native std::string constructor; an imp row returns 0 otherwise, which makes operator new throw bad_alloc) and the malloc inside the native __cxa_allocate_exception (call 2) are forced to return fresh nodes (FNFUZZ_FAULT), the std::string / out_of_range constructors run natively, and entering __cxa_throw (a function DEFINED in this image, stock 97c19308, so it is not an interposable import) is the terminal event, FNFUZZ_ENDAT=97c19308=bd9d0 (head354 sbs offset): the call (type_info, destructor pointers) is recorded and the trial ends as a normal return, identically on both sides (needs fnfuzz cov11). The arena digest covers the exception object (message string pointer).
type CUEXC 0x100
type CUTSREP 0x80
func __ZSt20__throw_out_of_rangePKc
  arg 0 str "index out of range"
