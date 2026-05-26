.data
dummy:	.word	0

.text
main:
	addi	$t0, $zero, 0		# t0 = 0
	add	$t1, $t0, $t0		# t1 = 0 (R-type)
	beq	$t1, $zero, skip	# branch data hazard (1 stall), t1==0 -> TAKEN
	addi	$t2, $zero, 99		# flushed (not executed)
skip:
	li	$v0, 10
	syscall
