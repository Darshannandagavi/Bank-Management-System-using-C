CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
SRCDIR = src
OBJ = $(SRCDIR)/main.o $(SRCDIR)/gui.o $(SRCDIR)/account.o $(SRCDIR)/transaction.o $(SRCDIR)/admin.o
TARGET = banking

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

$(SRCDIR)/main.o: $(SRCDIR)/main.c
	$(CC) $(CFLAGS) -c $< -o $@

$(SRCDIR)/gui.o: $(SRCDIR)/gui.c
	$(CC) $(CFLAGS) -c $< -o $@

$(SRCDIR)/account.o: $(SRCDIR)/account.c
	$(CC) $(CFLAGS) -c $< -o $@

$(SRCDIR)/transaction.o: $(SRCDIR)/transaction.c
	$(CC) $(CFLAGS) -c $< -o $@

$(SRCDIR)/admin.o: $(SRCDIR)/admin.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRCDIR)/*.o $(TARGET)

.PHONY: all clean
