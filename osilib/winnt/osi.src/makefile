
all:    osi osidlld

osi lib:
		$(MAKE) $(MFLAGS) -f makefile.lib

#osidlls dlls:
#		$(MAKE) $(MFLAGS) -f makefile.dls

osidlld dlld:
		$(MAKE) $(MFLAGS) -f makefile.dld

clean:
	-del /q obj.lib\*.obj
	-del /q obj.dld\*.obj
