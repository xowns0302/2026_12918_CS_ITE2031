.data
a:	.word	3
b:	.word	7

.text
main:
	lw	$t0, a($gp)
	lw	$t1, b($gp)
	add	$t2, $t0, $t1
	slt	$t3, $t0, $t1
	nor	$t4, $t0, $t1
	addi	$t5, $zero, 10
	beq	$t5, $t2, store
	j	main
store:
	sw	$t2, a($gp)
	li	$v0, 10
	syscall
