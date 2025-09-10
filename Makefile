all : 
	(cd src; make all; mv hitori ..)

clean : 
	(rm hitori; cd src; make clean)

#help