#include "scheme.h"
#include <cassert>
#include <cstdio>

namespace base::assertion {
void log(const char *msg, const char *file, int n) {
	fprintf(stderr, "%s: %s %d", msg, file, n);
}
} // namespace base::assertion

template <typename Response>
bool accepts(const mtpBuffer &words, mtpTypeId expected) {
	const auto data = words.constData();
	auto from = data;
	const auto end = from + words.size();
	Response result;
	return result.read(from, end) && from == end && result.type() == expected;
}

int main() {
	for (const auto legacy : { false, true }) {
		auto words = mtpBuffer();
		words.push_back(legacy ? 0x15ba6c40 : mtpc_messages_dialogs);
		if (!legacy) words.push_back(0);
		for (auto i = 0; i != 4; ++i) {
			words.push_back(0x1cb5c415);
			words.push_back(0);
		}
		assert(accepts<MTPmessages_Dialogs>(words, mtpc_messages_dialogs));
		words.removeLast();
		assert(!accepts<MTPmessages_Dialogs>(words, mtpc_messages_dialogs));
	}
	assert(accepts<MTPDraftMessage>({ 0x1b0c841a, 0 }, mtpc_draftMessageEmpty));
	assert(accepts<MTPDraftMessage>({ mtpPrime(mtpc_draftMessageEmpty), 0 }, mtpc_draftMessageEmpty));
	assert(!accepts<MTPmessages_Dialogs>({ 0x1234, 0 }, mtpc_messages_dialogs));
	puts("Dialog and draft formats 233 and 236 OK");
}
