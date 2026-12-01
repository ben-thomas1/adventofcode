LANGS := c python rust

.PHONY: clean

clean:
	@for dir in $(LANGS); do \
		$(MAKE) -C "$$dir" clean || exit $$?; \
	done
