# _InitPreprocessor (stock 97b88598) MASKED row (fork F, Dec 19): arena word 0x1158 (the rebuilt-only _cpp+0x158 = 110, #12 backport; stock struct is 0x158 bytes) is masked via FNFUZZ_MASKWORDS=1158; gwatchp SRD_CPP+0x158 nodigest prints the value (WATCHDUMP) without entering the digest
type IPMAL 0x1000
func _InitPreprocessor
gwatchp SRD_CPP - 0x158 1 nodigest
