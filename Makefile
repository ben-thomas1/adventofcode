YEARS := 2015 2016 2024 2025

.PHONY: clean

clean:
	@for dir in $(YEARS); do \
		$(MAKE) -C "$$dir" clean || exit $$?; \
	done
