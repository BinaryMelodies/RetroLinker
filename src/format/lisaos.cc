
#include "lisaos.h"

#include "../dumper/dumper.h"

using namespace Apple;

void LisaFormat::ReadFile(const std::shared_ptr<Linker::Reader>& rd)
{
	// TODO
}

offset_t LisaFormat::WriteFile(const std::shared_ptr<Linker::Writer>& wr) const
{
	// TODO
	return offset_t(-1);
}

offset_t LisaFormat::ImageSize() const
{
	// TODO
	return offset_t(-1);
}

void LisaFormat::Dump(Dumper::Dumper& dump) const
{
	dump.SetEncoding(Dumper::Block::encoding_macroman);

	dump.SetTitle("Lisa OS object format");
	Dumper::Region file_region("File", file_offset, ImageSize(), 8);
	file_region.Display(dump, Dumper::Header);

	// TODO
}

