#ifndef LISAOS_H
#define LISAOS_H

#include "../linker/format.h"

/* Lisa OS object files */

namespace Apple
{
	class LisaFormat : public Linker::Format
	{
	public:
		class Record
		{
		public:
			enum Type
			{
				EOFMark = 0x00,
				ModuleName = 0x80,
				EndBlock = 0x81,
				EntryPoint = 0x82,
				External = 0x83,
				StartAddress = 0x84,
				CodeBlock = 0x85,
				Relocation = 0x86,
				CommonReloc = 0x87,
				ShortExternal = 0x89,
				UnitBlock = 0x92,
				Executable = 0x98,
				VersionCtrl = 0x99,
				SegmentTable = 0x9A,
				UnitTable = 0x9B,
				SegLocation = 0x9C,
				UnitLocation = 0x9D,
				FilesBlock = 0x9E,
				// TODO: InterfLoc, the documentation claims that both 0x86 and 0x92 are its type, colliding with either Relocation or UnitBlock
				// TODO: PackedCode and PackTable do not seem to have an associated record type byte
			};

			virtual ~Record() = default;
			static std::shared_ptr<Record> ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd);
			virtual void ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd, offset_t record_size) = 0;
			virtual offset_t WriteFile(const LisaFormat& format, const std::shared_ptr<Linker::Writer>& wr) const = 0;
			virtual offset_t ImageSize(const LisaFormat& format) const = 0;
			virtual void Dump(const LisaFormat& format, Dumper::Dumper& dump, size_t record_index, offset_t record_offset) const = 0;
			virtual Type GetRecordType(const LisaFormat& format) const = 0;
		};

		class UnknownRecord : public Record
		{
		public:
			Type record_type;
			std::shared_ptr<Linker::Contents> contents = nullptr;

			UnknownRecord(Type record_type = Record::EOFMark) : record_type(record_type) { }

			void ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd, offset_t record_size) override;
			offset_t WriteFile(const LisaFormat& format, const std::shared_ptr<Linker::Writer>& wr) const override;
			offset_t ImageSize(const LisaFormat& format) const override;
			void Dump(const LisaFormat& format, Dumper::Dumper& dump, size_t record_index, offset_t record_offset) const override;
			Type GetRecordType(const LisaFormat& format) const override;
		};

		class VersionCtrlRecord : public Record
		{
		public:
			int32_t SysNum = 0;
			int32_t MinSys = 0;
			int32_t MaxSys = 0;
			int32_t Reserv[3] = { 0 };

			void ReadFile(LisaFormat& format, const std::shared_ptr<Linker::Reader>& rd, offset_t record_size) override;
			offset_t WriteFile(const LisaFormat& format, const std::shared_ptr<Linker::Writer>& wr) const override;
			offset_t ImageSize(const LisaFormat& format) const override;
			void Dump(const LisaFormat& format, Dumper::Dumper& dump, size_t record_index, offset_t record_offset) const override;
			Type GetRecordType(const LisaFormat& format) const override;
		};

		std::vector<std::shared_ptr<Record>> records;

		void ReadFile(const std::shared_ptr<Linker::Reader>& rd) override;
		offset_t WriteFile(const std::shared_ptr<Linker::Writer>& wr) const override;
		offset_t ImageSize() const override;
		void Dump(Dumper::Dumper& dump) const override;
	};
};

#endif /* LISAOS_H */
