
#include "lisaos.h"

#include "../linker/buffer.h"
#include "../linker/reader.h"
#include "../linker/writer.h"
#include "../dumper/dumper.h"

using namespace Apple;

//// LisaFormat::Record

std::shared_ptr<LisaFormat::Record> LisaFormat::Record::ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd)
{
	std::shared_ptr<LisaFormat::Record> record;

	uint8_t record_type = rd->ReadUnsigned(1);
	uint32_t record_size = rd->ReadUnsigned(3);

	switch(record_type)
	{
	case EOFMark:
	case ModuleName:
	case EndBlock:
	case EntryPoint:
	case External:
	case StartAddress:
	case CodeBlock:
	case Relocation:
	case CommonReloc:
	case ShortExternal:
	case UnitBlock:
	case Executable:
	case VersionCtrl:
	case SegmentTable:
	case UnitTable:
	case SegLocation:
	case UnitLocation:
	case FilesBlock:
	default:
		record = std::make_shared<UnknownRecord>(Type(record_type));
		break;
	}

	Linker::Debug << "Record size: " << std::hex << (rd->Tell() - 4) << ":" << record_size << std::dec << std::endl;
	if(record_size >= 4)
	{
		record_size -= 4;
	}
	else
	{
		Linker::Error << "Error: Record size " << record_size << " under 4 bytes" << std::endl;
		//rd->Skip(relative_offset_t(record_size) - 4);
		record_size = 0;
	}

	record->ReadFile(format, rd, record_size);

	return record;
}

//// LisaFormat::UnknownRecord

void LisaFormat::UnknownRecord::ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd, offset_t record_size)
{
	auto buffer = std::make_shared<Linker::Buffer>(record_size);
	buffer->ReadFile(rd);
	contents = buffer;
}

offset_t LisaFormat::UnknownRecord::WriteFile(const LisaFormat& format, const std::shared_ptr<Linker::Writer>& wr) const
{
	offset_t image_size = ImageSize(format);
	wr->WriteWord(1, GetRecordType(format));
	wr->WriteWord(3, image_size);

	contents->WriteFile(wr);
	return image_size;
}

offset_t LisaFormat::UnknownRecord::ImageSize(const LisaFormat& format) const
{
	return 4 + contents->ImageSize();
}

void LisaFormat::UnknownRecord::Dump(const LisaFormat& format, Dumper::Dumper& dump, size_t record_index, offset_t record_offset) const
{
	static std::map<offset_t, std::string> record_type_descriptions =
	{
		{ EOFMark,       "EOFMark" },
		{ ModuleName,    "ModuleName" },
		{ EndBlock,      "EndBlock" },
		{ EntryPoint,    "EntryPoint" },
		{ External,      "External" },
		{ StartAddress,  "StartAddress" },
		{ CodeBlock,     "CodeBlock" },
		{ Relocation,    "Relocation" },
		{ CommonReloc,   "CommonReloc" },
		{ ShortExternal, "ShortExternal" },
		{ UnitBlock,     "UnitBlock" },
		{ Executable,    "Executable" },
		{ VersionCtrl,   "VersionCtrl" },
		{ SegmentTable,  "SegmentTable" },
		{ UnitTable,     "UnitTable" },
		{ SegLocation,   "SegLocation" },
		{ UnitLocation,  "UnitLocation" },
		{ FilesBlock,    "FilesBlock" },
	};

	Dumper::Region record_region("Region", record_offset, ImageSize(format), 8);
	record_region.InsertField(0, "Index", Dumper::DecDisplay::Make(), offset_t(record_index + 1));
	record_region.AddField("Type", Dumper::ChoiceDisplay::Make(record_type_descriptions, Dumper::HexDisplay::Make(2)), offset_t(GetRecordType(format)));
	record_region.Display(dump, Dumper::Header);

	Dumper::Block record_block("Region", record_offset + 4, contents->AsImage(), 0, 8);
	record_block.InsertField(0, "Index", Dumper::DecDisplay::Make(), offset_t(record_index + 1));
	record_block.Display(dump, Dumper::Image);
}

LisaFormat::Record::Type LisaFormat::UnknownRecord::GetRecordType(const LisaFormat& format) const
{
	return record_type;
}

//// LisaFormat::VersionCtrlRecord

void LisaFormat::VersionCtrlRecord::ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd, offset_t record_size)
{
	// TODO
}

offset_t LisaFormat::VersionCtrlRecord::WriteFile(const LisaFormat& format, const std::shared_ptr<Linker::Writer>& wr) const
{
	// TODO
	return offset_t(-1);
}

offset_t LisaFormat::VersionCtrlRecord::ImageSize(const LisaFormat& format) const
{
	// TODO
	return offset_t(-1);
}

void LisaFormat::VersionCtrlRecord::Dump(const LisaFormat& format, Dumper::Dumper& dump, size_t record_index, offset_t record_offset) const
{
	// TODO
}

LisaFormat::Record::Type LisaFormat::VersionCtrlRecord::GetRecordType(const LisaFormat& format) const
{
	return Record::VersionCtrl;
}

//// LisaFormat

void LisaFormat::ReadFile(const std::shared_ptr<Linker::Reader>& rd)
{
	rd->endiantype = ::BigEndian;
	offset_t end = rd->GetImageEnd();

	while(rd->Tell() < end)
	{
		auto record = Record::ReadFile(*this, rd);
		records.push_back(record);
		if(record->GetRecordType(*this) == Record::EOFMark)
		{
			break;
		}
	}
}

offset_t LisaFormat::WriteFile(const std::shared_ptr<Linker::Writer>& wr) const
{
	wr->endiantype = ::BigEndian;
	offset_t total_size = 0;

	for(auto record : records)
	{
		total_size += record->WriteFile(*this, wr);
	}

	return total_size;
}

offset_t LisaFormat::ImageSize() const
{
	offset_t total_size = 0;

	for(auto record : records)
	{
		total_size += record->ImageSize(*this);
	}

	return total_size;
}

void LisaFormat::Dump(Dumper::Dumper& dump) const
{
	dump.SetEncoding(Dumper::Block::encoding_macroman);

	dump.SetTitle("Lisa OS object format");
	Dumper::Region file_region("File", file_offset, ImageSize(), 8);
	file_region.Display(dump, Dumper::Header);

	offset_t current_offset = file_offset;
	size_t record_index = 0;
	for(auto record : records)
	{
		record->Dump(*this, dump, record_index, current_offset);
		current_offset += record->ImageSize(*this);
		record_index ++;
	}
}

