TARGET = healkristin
CC = gcc
CFLAGS = -Wall -std=c99 -O3
OBJS = main.o tasks.o list.o aux.o union_find.o position.o graph.o
TEST_DIR ?= BabyOnes
TEST_DIRS = BabyOnes ChildOnes PreTeenOnes TeenOnes

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) -lm

main.o: main.c position.h tasks.h graph.h
	$(CC) $(CFLAGS) -c main.c -o main.o 

position.o: position.c position.h
	$(CC) $(CFLAGS) -c position.c -o position.o

tasks.o: tasks.c tasks.h union_find.h graph.h
	$(CC) $(CFLAGS) -c tasks.c -o tasks.o

aux.o: aux.c aux.h 
	$(CC) $(CFLAGS) -c aux.c -o aux.o

graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c graph.c -o graph.o

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c -o list.o

union_find.o: union_find.c union_find.h
	$(CC) $(CFLAGS) -c union_find.c -o union_find.o

# corre todos os testes das duas pastas, acho q n funciona super bem lowkey
test-all1: $(TARGET)
	@for d in $(TEST_DIRS); do \
		for f in $$d/*.quests; do \
			base=$${f%.quests}; \
			echo "A executar teste: $$base"; \
			./$(TARGET) $$base.quests $$base.map $$base.position; \
		done; \
	done

# corre os testes duma pasta em específico, usas tipo make test-dir TEST_DIR=ChildOnes
test-dir: $(TARGET)
	@for f in $(TEST_DIR)/*.quests; do \
		base=$${f%.quests}; \
		echo "A executar teste: $$base"; \
		./$(TARGET) $$base.quests $$base.map $$base.position; \
	done

# corre um teste, make run t=Child01 TEST_DIR=ChildOnes
run: $(TARGET)
	./$(TARGET) $(TEST_DIR)/$(t).quests $(TEST_DIR)/$(t).map $(TEST_DIR)/$(t).position

test-all2: $(TARGET)
	@for d in $(TEST_DIRS); do \
		[ -d "$$d" ] || continue; \
		for f in "$$d"/*.quests; do \
			[ -f "$$f" ] || continue; \
			base="$${f%.quests}"; \
			echo "A executar: $$base"; \
			./$(TARGET) "$$base.quests" "$$base.map" "$$base.position"; \
		done; \
	done

test-dir: $(TARGET)
	@for f in "$(TEST_DIR)"/*.quests; do \
		[ -f "$$f" ] || continue; \
		base="$${f%.quests}"; \
		echo "A executar: $$base"; \
		./$(TARGET) "$$base.quests" "$$base.map" "$$base.position"; \
	done

# Corre um teste pelo nome completo: make run TEST_DIR=Number_five-04 t=AED_number_five-031
run: $(TARGET)
	./$(TARGET) "$(TEST_DIR)/$(t).quests" "$(TEST_DIR)/$(t).map" "$(TEST_DIR)/$(t).position"

# Atalho so pelo numero do teste: make run-n n=031
run-n: $(TARGET)
	@f=$$(ls Number_five-*/AED_number_five-$(n).quests 2>/dev/null | head -n 1); \
	if [ -z "$$f" ]; then \
		echo "Teste $(n) nao encontrado."; \
		exit 1; \
	fi; \
	base="$${f%.quests}"; \
	echo "A executar: $$base"; \
	./$(TARGET) "$$base.quests" "$$base.map" "$$base.position"

# Compara os .results gerados com os .ProfSol numa pasta: make diff-dir TEST_DIR=Number_five-04
diff-dir: test-dir
	@for f in "$(TEST_DIR)"/*.quests; do \
		[ -f "$$f" ] || continue; \
		base="$${f%.quests}"; \
		if [ -f "$$base.ProfSol" ]; then \
			if diff -q "$$base.results" "$$base.ProfSol" > /dev/null; then \
				echo "[OK]   $$base"; \
			else \
				echo "[DIFF] $$base"; \
			fi; \
		fi; \
	done

# Compara todos os testes com os respetivos .ProfSol
diff-all: test-all
	@for d in $(TEST_DIRS); do \
		[ -d "$$d" ] || continue; \
		for f in "$$d"/*.quests; do \
			[ -f "$$f" ] || continue; \
			base="$${f%.quests}"; \
			if [ -f "$$base.ProfSol" ]; then \
				if diff -q "$$base.results" "$$base.ProfSol" > /dev/null; then \
					echo "[OK]   $$base"; \
				else \
					echo "[DIFF] $$base"; \
				fi; \
			fi; \
		done; \
	done

clean:
	rm -f $(OBJS) $(TARGET)

clean-results:
	@for d in $(TEST_DIRS); do \
		rm -f "$$d"/*.results; \
	done