LANG := rust c python

.PHONY: clean $(LANG)

clean:
    @for l in $(LANG); do \
        echo "==> Cleaning lang: $$l"; \
        $(MAKE) -C $$l clean; \
    done
