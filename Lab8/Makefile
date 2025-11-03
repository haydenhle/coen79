#
# Sin-Yaw Wang <swang24@scu.edu>
# Ring Buffer Makefile
#
CXX=c++
STD=-std=c++20
OPT=-g
CXXFLAGS=${STD} ${OPT}
TARFLAGS=--no-mac-metadata 
TAR=ringbuf.tar

%.o: %.cxx
	$(CXX) -c $(CXXFLAGS) $<

SRCS=rbmain.cxx iterops.cxx ringbuf.cxx transact.cxx
OBJS=$(SRCS:.cxx=.o) 

ALL=ringbuf

all:	$(ALL)

ringbuf:	$(OBJS)
	$(CXX) -o $@ $(CXXFLAGS) $+

clean:
	/bin/rm -f $(OBJS) $(EXTERNOBJS) $(ALL) $(TAR)
	/bin/rm -rf $(ALL:=.dSYM)

depend: $(SRCS)
	TMP=`mktemp -p .`; export TMP; \
	sed -e '/^# DEPENDENTS/,$$d' Makefile > $$TMP; \
	echo '# DEPENDENTS' >> $$TMP; \
	$(CXX) -MM -I$(INC) $+ >> $$TMP; \
	/bin/mv -f $$TMP Makefile

# DEPENDENTS
iterops.o: iterops.cxx ringbuf.h
ringbuf.o: ringbuf.cxx ringbuf.h
transact.o: transact.cxx transact.h
