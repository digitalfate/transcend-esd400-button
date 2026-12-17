CC = gcc
CFLAGS = -Wall -Wextra -O2 $(shell pkg-config --cflags libusb-1.0)
LDFLAGS = $(shell pkg-config --libs libusb-1.0)

TARGET = esd400-button
SRC = esd400-button.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

install: $(TARGET)
	install -Dm 755 $(TARGET) /usr/local/bin/$(TARGET)
	install -Dm 644 99-esd400.rules /etc/udev/rules.d/99-esd400.rules
	install -Dm 644 esd400-button.service /etc/systemd/system/esd400-button.service
	mkdir -p /etc/esd400-button
	@if [ ! -f /etc/esd400-button/on-press.sh ]; then \
		install -m 755 on-press.sh /etc/esd400-button/on-press.sh; \
	fi
	udevadm control --reload-rules && udevadm trigger

uninstall:
	rm -f /usr/local/bin/$(TARGET)
	rm -f /etc/udev/rules.d/99-esd400.rules
	rm -f /etc/systemd/system/esd400-button.service
	systemctl daemon-reload
	udevadm control --reload-rules && udevadm trigger

clean:
	rm -f $(TARGET) *.o

.PHONY: all install uninstall clean
