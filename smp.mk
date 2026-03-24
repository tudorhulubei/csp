# Detect the number of MOSIX nodes in the cluster, if any.
MOSIX_NODES := $(shell\
		nodes=0;\
		for node in /proc/mosix/nodes/*; do\
		    status=`cat $$node/status 2>/dev/null`;\
		    if [ x"$$status" = x"3" ]; then\
			nodes=`expr $$nodes + 1`;\
		    fi;\
		done;\
		echo $$nodes)

# We want to avoid getting warnings about forcing -jN in sub-makes
# from GNU make >= 3.78, but we also want to keep using the cpu
# detection code thus not having to type -jN explicitly, even when
# doing make in a subdirectory.  The only way to do this is to only
# use -jN when MAKELEVEL is 0.  --Tudor
ifeq ($(MAKELEVEL), 0)
    ifeq ($(origin MAKE), default)
	ifeq ($(MOSIX_NODES), 0)
	    MAKE := make -j $(CPUS)
	else
	    ifneq (,$(findstring mmake, $(MAKE)))
#		Force MAKELEVEL to 0 since this is going to be
#		executed remotely.  FIXME: This might run more jobs
#		than specified.  We'll still get the "disabling
#		jobserver mode" warning.
	        MAKE := mmake -j $(CPUS) MAKELEVEL=0
	    else
#		The user called `make' instead of `mmake', therefore
#		that's what we should propagate.
		MAKE := make -j $(CPUS)
	    endif
	endif
    endif
endif

# Note that directories that do not have subdirectories should still
# set SUBDIRS in Makefile.am (to nothing), otherwise -jN will not be
# used regardless of the value of MAKE.  This seems to be due to the
# fact that make will not be called through $(MAKE) and thus -jN is
# not passed.
