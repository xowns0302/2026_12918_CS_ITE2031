.data

.text
main:
	add	$t2, $t0, $t1
	slt	$t3, $t0, $t1
	nor	$t4, $t0, $t1
	nop
	syscall
