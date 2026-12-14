#ifndef LISAOS_H
#define LISAOS_H

#include "../linker/format.h"

/* Lisa OS object files */

namespace Apple
{
	class LisaFormat : public Linker::Format
	{
	public:
		void ReadFile(const std::shared_ptr<Linker::Reader>& rd) override;
		offset_t WriteFile(const std::shared_ptr<Linker::Writer>& wr) const override;
		offset_t ImageSize() const override;
		void Dump(Dumper::Dumper& dump) const override;
	};
};

#endif /* LISAOS_H */
