.data

.text
main:
	addi	$t0, $zero, 0
	addi	$t1, $zero, 3
loop:
	beq	$t0, $t1, done
	addi	$t0, $t0, 1	
	j	loop
done:
	syscall
