obj = runtime.obj
bin = runtime.exe

CC = wcc
LD = wlink
CFLAGS = -s -zq -bt=dos -os

$(bin): $(obj)
	$(LD) name $@ system dos file { $(obj) } $(LDFLAGS)

.c.obj:
	$(CC) -fo=$@ $(CFLAGS) $<

clean: .symbolic
	del *.obj
	del $(bin)
