.data
src:	.word	100
dst:	.word	0

.text
main:
	lw	$t0, src($gp)		# t0 = 100 (load)
	sw	$t0, dst($gp)		# data[1] = 100 (load-use hazard: stall 1, then SW forwarding)
	li	$v0, 10
	syscall
