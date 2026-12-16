#include "scheme.h"
#include "exd/ebla_proxy_policy.h"
#include "mtproto/network_layer.h"
#include "wallet/wallet_internal_gram_amount.h"
#ifdef NDEBUG
#error Assertions must be enabled
#endif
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
	using namespace Exd::WsProxy;
	constexpr auto key = u"0123456789abcdef0123456789abcdef";
	const auto local = u"127.0.0.1";
	assert(MatchesLocalBridge(local, u"dd0123456789abcdef0123456789abcdef", key));
	assert(MatchesLocalBridge(local, u"ee0123456789abcdef0123456789abcdef616263", key));
	assert(!MatchesLocalBridge(local, u"dd1123456789abcdef0123456789abcdef", key));
	assert(!MatchesLocalBridge(local, u"dd", u""));
	assert(!MatchesLocalBridge(u"proxy.test", u"dd0123456789abcdef0123456789abcdef", key));
	for (const auto telegram : { true, false, true }) {
		assert(UseSelectedProxy(true, telegram, true) == telegram);
		assert(UseSelectedProxy(true, telegram, false));
		assert(!UseSelectedProxy(false, telegram, false));
		assert(!UseSelectedProxy(false, telegram, true));
	}
	puts("TgWsProxy per-account policy OK");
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
	constexpr auto current = MTP::details::kCurrentLayer;
	static_assert(current == 236);
	constexpr auto vectorId = mtpPrime(0x1cb5c415);
	for (const auto layer : { 236, 233, 236 }) {
		const auto legacy = layer == 233;
		assert(MTP::NetworkLayer(legacy, current) == layer);
		for (const auto slice : { false, true }) {
			const auto id = slice ? mtpc_updates_differenceSlice : mtpc_updates_difference;
			auto words = mtpBuffer{ mtpPrime(legacy ? (slice ? 0xa8fb1981U : 0xf49ca0U) : id) };
			if (!legacy) words.append({ 1, vectorId, 0 });
			for (auto i = 0; i != 5; ++i) words.append({ vectorId, 0 });
			words.append({ mtpPrime(mtpc_updates_state), 1, 2, 3, 4, 5 });
			assert(accepts<MTPupdates_Difference>(words, id));
			words.removeLast();
			assert(!accepts<MTPupdates_Difference>(words, id));
		}
		auto channel = mtpBuffer{
			mtpPrime(legacy ? 0x2064674e : mtpc_updates_channelDifference), 1, 7 };
		for (auto i = 0; i != 4; ++i) channel.append({ vectorId, 0 });
		assert(accepts<MTPupdates_ChannelDifference>(channel, mtpc_updates_channelDifference));
		assert(accepts<MTPUpdate>({
			mtpPrime(legacy ? 0x108d941f : mtpc_updateChannelTooLong), 1, 9, 0, 7
		}, mtpc_updateChannelTooLong));
		assert(accepts<MTPmessages_ForumTopics>({
			mtpPrime(legacy ? 0x367617d3 : mtpc_messages_forumTopics), 0, 1,
			vectorId, 1, mtpc_forumTopicDeleted, 42,
			vectorId, 0, vectorId, 0, vectorId, 0, 7
		}, mtpc_messages_forumTopics));
		assert(accepts<MTPauth_SendCode>({
			mtpPrime(0xa677244f), 0, 1, 0, mtpPrime(0xad253d78), 0
		}, mtpc_auth_sendCode));
		assert(accepts<MTPauth_SentCode>({
			0x5e002502, 0, 0x3dbb5986, 5, 0
		}, mtpc_auth_sentCode));
		assert(accepts<MTPmessages_SendMessage>({
			mtpPrime(0xfef48f62), 0, mtpPrime(mtpc_inputPeerSelf), 0x4101, 123, 0
		}, mtpc_messages_sendMessage));
		assert(accepts<MTPUpdates>({
			mtpPrime(0x9015e101), 2, 9, 10, 1, 123
		}, mtpc_updateShortSentMessage));
	}
	using namespace Wallet::InternalGram;
	assert(Recipient(" goram:1780243200 ") == 1780243200);
	assert(Recipient("gram:1780243200") == Recipient("1780243200"));
	assert(!Recipient("goram:-1") && !Recipient("goram:1x"));
	assert(OwnAddress("gram:42", 42) && OwnAddress("goram:42", 42));
	assert(!OwnAddress("42", 42) && !OwnAddress("gram:43", 42));
	assert(ParseAmount("1,000000001") == kScale + 1);
	assert(ParseAmount("0.0000000001") == 0);
	assert(ParseAmount("9223372036.854775808") == 0);
	assert(Payload(1, "ok") == QByteArray("GRAM/1 1\nok"));
	assert(!Payload(0, "ok") && !Payload(1, QString(1025, u'a')));
	puts("MTProto 236/233/236, login, messages, channels, topics and GORAM OK");
}
