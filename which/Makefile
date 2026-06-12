CC = wcc
LD = wlink
CFLAGS = -zq -bt=dos -ms -os

which.exe: which.obj
	$(LD) name $@ system dos file { $< }

.c.obj:
	$(CC) $(CFLAGS) $<

clean: .symbolic
	del *.obj
	del *.exe
