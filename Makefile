include $(DEVKITPPC)/wii_rules

TARGET := quickjswii
SOURCES := .
DATA := 
INCLUDES := -Iinclude -Ilibs/quickjs
LIBS := -lfat -lwiiuse -lbte -logc -lm

CFLAGS := -O2 -Wall $(INCLUDES)
LDFLAGS := libs/quickjs/libquickjs.a

all: $(TARGET).dol

clean:
	rm -f *.o $(TARGET).elf $(TARGET).dol
