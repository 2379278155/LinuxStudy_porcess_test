CC:=gcc
system_test: system_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

fork_test: fork_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

fork_fd_test:fork_fd_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@
	
erlou:erlou.c 
	-$(CC) -o $@ $^

execve_test:execve_test.c erlou
	-$(CC) -o $@ $<
	-./$@
	-rm ./$@ ./$(word 2 ,$^)

execve_fork_test:execve_fork_test.c erlou
	-$(CC) -o $@ $(firstword $^)
	-./$@
	-rm ./$@ ./$(lastword $^)

waitpid_test:waitpid_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@ 

perror_test:perror_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@ 

errno_test:errno_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@ 

unnamed_pipe_test:unnamed_pipe_test.c
	-$(CC) -o $@ $^
	-./$@ nihao
	-rm ./$@ 

fifo_write:fifo_write.c
	-$(CC) -o $@ $^


fifo_read:fifo_read.c
	-$(CC) -o $@ $^


shared_memory:shared_memory.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

father_son_mq_test:father_son_mq_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

#测试存档
