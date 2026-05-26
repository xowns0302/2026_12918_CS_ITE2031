.data
dummy:	.word	0

.text
main:
	addi $t0, $zero, 5	# t0 = 5
	nop
	nop
	addi $t1, $zero, 3	# t1 = 3
	nop
	nop
	add	$t2, $t0, $t1	# t2 = 8 (no hazard)
	nop
	li	$v0, 10
	syscall
