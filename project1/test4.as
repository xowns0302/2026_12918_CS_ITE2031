.data

.text
main:
	addi	$a0, $zero, 7
	jal	func
	syscall
func:
	addi	$v0, $a0, 1
	jr	$ra
