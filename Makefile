
LINKER_HEADERS=$(addprefix src/linker/, buffer.h format.h image.h location.h module.h module_collector.h options.h position.h reader.h reference.h relocation.h resolution.h section.h segment.h segment_manager.h symbol_definition.h symbol_name.h table_section.h target.h writer.h)
LINKER_CXXFILES=$(LINKER_HEADERS:.h=.cc)
LINKER_OFILES=$(LINKER_CXXFILES:.cc=.o)

FORMAT_HEADERS=$(addprefix src/format/, 8bitexe.h aif.h aout.h apple.h arch.h as86obj.h binary.h bflt.h bwexp.h coff.h cpm68k.h cpm86.h cpm8k.h cwexe.h dosexe.h elf.h emxaout.h epoc.h geos.h gsos.h huexe.h hunk.h java.h leexe.h lisaos.h macho.h macos.h minix.h mpwobj.h mzexe.h neexe.h o65.h omf.h pcos.h peexe.h pefexe.h pharlap.h pmode.h wasm.h w3w4.h xenix.h xpexp.h)
FORMAT_CXXFILES=$(FORMAT_HEADERS:.h=.cc)
FORMAT_OFILES=$(FORMAT_CXXFILES:.cc=.o)

DUMPER_HEADERS=src/dumper/dumper.h
DUMPER_CXXFILES=$(DUMPER_HEADERS:.h=.cc)
DUMPER_OFILES=$(DUMPER_CXXFILES:.cc=.o)

SCRIPT_HEADERS=src/script/script.h
SCRIPT_CXXFILES=src/script/scan.cc src/script/parse.tab.cc
SCRIPT_OFILES=$(SCRIPT_CXXFILES:.cc=.o)

RUNTIME_HEADERS=$(addprefix src/runtime/, value.h resource.h)
RUNTIME_CXXFILES=$(RUNTIME_HEADERS:.h=.cc)
RUNTIME_OFILES=$(RUNTIME_CXXFILES:.cc=.o)

MAIN_HEADERS=src/common.h src/unicode.h src/formats.h
MAIN_CXXFILES=$(MAIN_HEADERS:.h=.cc)
MAIN_OFILES=$(MAIN_CXXFILES:.cc=.o)

CXXFLAGS_FLEX=-Wall -Wsuggest-override -Woverloaded-virtual -Wvla -std=c++20
CXXFLAGS_FLEX+= -O2
CXXFLAGS_FLEX+= -g
CXXFLAGS=$(CXXFLAGS_FLEX) -Wold-style-cast
LDFLAGS=-O2

all: link dump res

.PHONY: all clean distclean tests tests_clean verify force docs latex unittests

link: src/link.o $(MAIN_HEADERS) $(MAIN_OFILES) $(LINKER_HEADERS) $(LINKER_OFILES) $(FORMAT_HEADERS) $(FORMAT_OFILES) $(DUMPER_HEADERS) $(DUMPER_OFILES) $(SCRIPT_HEADERS) $(SCRIPT_OFILES) $(RUNTIME_HEADERS) $(RUNTIME_OFILES)
	$(CXX) -o link src/link.o $(MAIN_OFILES) $(LINKER_OFILES) $(FORMAT_OFILES) $(DUMPER_OFILES) $(SCRIPT_OFILES) $(CXXFLAGS) $(LDFLAGS)

dump: src/dump.o $(MAIN_HEADERS) $(MAIN_OFILES) $(LINKER_HEADERS) $(LINKER_OFILES) $(FORMAT_HEADERS) $(FORMAT_OFILES) $(DUMPER_HEADERS) $(DUMPER_OFILES) $(SCRIPT_HEADERS) $(SCRIPT_OFILES) $(RUNTIME_HEADERS) $(RUNTIME_OFILES)
	$(CXX) -o dump src/dump.o $(MAIN_OFILES) $(LINKER_OFILES) $(FORMAT_OFILES) $(DUMPER_OFILES) $(SCRIPT_OFILES) $(RUNTIME_OFILES) $(CXXFLAGS) $(LDFLAGS)

res: src/res.o $(MAIN_HEADERS) $(MAIN_OFILES) $(LINKER_HEADERS) $(LINKER_OFILES) $(FORMAT_HEADERS) $(FORMAT_OFILES) $(DUMPER_HEADERS) $(DUMPER_OFILES) $(SCRIPT_HEADERS) $(SCRIPT_OFILES) $(RUNTIME_HEADERS) $(RUNTIME_OFILES)
	$(CXX) -o res src/res.o $(MAIN_OFILES) $(LINKER_OFILES) $(FORMAT_OFILES) $(DUMPER_OFILES) $(SCRIPT_OFILES) $(RUNTIME_OFILES) $(CXXFLAGS) $(LDFLAGS)

force:
	rm -f link dump
	make all

clean: tests_clean
	rm -rf link src/link.o dump src/dump.o $(MAIN_OFILES) $(LINKER_OFILES) $(FORMAT_OFILES) $(RUNTIME_OFILES) $(DUMPER_OFILES) $(SCRIPT_OFILES) src/script/scan.cc src/script/parse.tab.cc src/script/parse.tab.hh

tests_clean:
	rm -f nomacfarload.o nomaccfmload.o
	$(MAKE) -C tests/1_hello clean
	$(MAKE) -C tests/2_asm clean
	$(MAKE) -C tests/3_extern clean
	$(MAKE) -C tests/4_ctest clean
	$(MAKE) -C tests/gui clean
	$(MAKE) -C tests/watcom clean
	$(MAKE) -C tests/rsx/z80 clean
	$(MAKE) -C tests/rsx/i86 clean
	$(MAKE) -C tests/dll clean
	$(MAKE) -C unittest clean

distclean: clean
	rm -rf *~ src/*~ src/format/*~ src/linker/*~ src/dumper/*~ src/script/*~ src/runtime/*~ tests/*~ __pycache__ results.xml
	rm -rf latex docs doxygen.log
	$(MAKE) -C tests/include distclean
	$(MAKE) -C tests/1_hello distclean
	$(MAKE) -C tests/2_asm distclean
	$(MAKE) -C tests/3_extern distclean
	$(MAKE) -C tests/4_ctest distclean
	$(MAKE) -C tests/gui distclean
	$(MAKE) -C tests/watcom distclean
	$(MAKE) -C tests/rsx/z80 distclean
	$(MAKE) -C tests/rsx/i86 distclean
	$(MAKE) -C tests/dll distclean
	$(MAKE) -C unittest distclean

tests: tests/nomacfarload.o tests/nomaccfmload.o
	$(MAKE) -C tests/1_hello
	$(MAKE) -C tests/2_asm
	$(MAKE) -C tests/3_extern
	$(MAKE) -C tests/4_ctest
	$(MAKE) -C tests/gui
	$(MAKE) -C tests/watcom
	$(MAKE) -C tests/rsx/z80
	$(MAKE) -C tests/dll
	$(MAKE) -C tests/rsx/i86

verify:
	$(MAKE) -C tests/1_hello verify
	$(MAKE) -C tests/2_asm verify
	$(MAKE) -C tests/3_extern verify
	$(MAKE) -C tests/4_ctest verify
	$(MAKE) -C tests/gui verify
	$(MAKE) -C tests/watcom verify
	$(MAKE) -C tests/rsx/z80 verify
	$(MAKE) -C tests/rsx/i86 verify
	$(MAKE) -C tests/dll verify

unittests: link
	$(MAKE) -C unittest
	unittest/main

docs:
	doxygen Doxyfile

latex: docs
	$(MAKE) -C latex

src/script/scan.o: src/script/scan.cc
	$(CXX) $(CXXFLAGS_FLEX) -c -o $@ $<

src/script/scan.cc: src/script/scan.lex src/script/parse.tab.hh
	flex -o $@ $<

src/script/parse.tab.hh: src/script/parse.tab.cc

src/script/parse.tab.cc: src/script/parse.yy
	bison -d -o $@ $<

# formats.cc depends on the current layout of the format files, so we need a special rule for it to be up to date
src/formats.o: src/formats.cc $(FORMAT_HEADERS)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

tests/nomacfarload.o: tests/nomacfarload.s
	m68k-elf-as --register-prefix-optional -m68000 $< -o $@

tests/nomaccfmload.o: tests/nomaccfmload.s
	m68k-elf-as --register-prefix-optional -m68000 $< -o $@

