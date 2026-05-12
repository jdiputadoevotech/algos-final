TOPICS := 01-AVL-and-BST \
          02-Dynamic-Programming \
          03-SkipList \
          04-Red-Black-Trees \
          05-B-Trees \
          06-DFS-BFS-TopoSort \
          07-Dijkstra-BellmanFord \
          08-Floyd-Warshall-Johnson

.PHONY: all clean blanks $(TOPICS)

all: $(TOPICS)

$(TOPICS):
	@echo "=== Building $@ ==="
	@$(MAKE) -C $@

clean:
	@for d in $(TOPICS); do \
		echo "=== Cleaning $$d ==="; \
		$(MAKE) -C $$d clean; \
	done

blanks:
	@for d in $(TOPICS); do \
		echo "=== Building blanks in $$d ==="; \
		$(MAKE) -C $$d blanks || true; \
	done
