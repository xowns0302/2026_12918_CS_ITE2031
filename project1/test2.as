.data
val1:	.word	5
val2:	.word	10

.text
main:
	lw	$t0, val1($gp)
	lw	$t1, val2($gp)
	addi	$t2, $t0, 3
	addi	$t1, $t1, -2
	sw	$t2, val1($gp)
	syscall
