all:
	@$(MAKE) -C cfg_engine

run:
	@$(MAKE) -C cfg_engine run

clean:
	@$(MAKE) -C cfg_engine clean

.PHONY: all run clean
