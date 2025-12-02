YEARS := 2015 2024 2025

.PHONY: clean $(YEARS)

clean:
	@for y in $(YEARS); do \
		echo "==> Cleaning year $$y"; \
		$(MAKE) -C $$y clean; \
	done

