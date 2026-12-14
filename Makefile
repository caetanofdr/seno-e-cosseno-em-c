CC = cc
CFLAGS = -Wall -Wextra
FONTES = seno-cosseno.c
EXEC = seno-cosseno

$(EXEC): $(FONTES)
	$(CC) $(CFLAGS) $(FONTES) -o $(EXEC)

run: $(EXEC)
	./$(EXEC)

debug: $(FONTES)
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined $(FONTES) -o $(EXEC)

clean:
	rm -f $(EXEC)

.PHONY: run clean
