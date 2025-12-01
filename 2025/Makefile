LANGS := c python rust

.PHONY: clean $(LANGS)

clean:
	@for l in $(LANGS); do \
		$(MAKE) -C $$l clean; \
	done

