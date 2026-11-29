// Standalone deterministic laboratory vectors, never linked into a node.
#include <mw/models/tx/Kernel.h>
#include <mw/models/wallet/StealthAddress.h>
#include <mw/crypto/Bulletproofs.h>
#include <mw/mmr/MMR.h>
#include <mw/crypto/Schnorr.h>
#include <iostream>
#include <iomanip>
#include <cassert>
// Fixed xorshift seed, fixture-only entropy. No production random.h changes.
void GetStrongRandBytes(unsigned char* out, int n) noexcept {
    static uint64_t seed = 0x3141592653589793ULL;
    for (int i=0;i<n;++i) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; out[i]=seed & 255; }
}
uint64_t GetRand(uint64_t max) noexcept {
    if (!max) return 0;
    uint64_t x;
    do { unsigned char b[8]; GetStrongRandBytes(b,8); x=0; for(int i=0;i<8;++i) x |= uint64_t(b[i]) << (8*i); } while (x < (uint64_t(0)-max)%max);
    return x%max;
}
static SecretKey key(unsigned char n) { std::array<uint8_t,32> a{}; a.back()=n; return SecretKey(a); }
static void emit(const char* label, const std::vector<uint8_t>& v) {
    std::cout << label << " "; for (uint8_t b:v) std::cout << std::hex << std::setw(2) << std::setfill('0') << unsigned(b); std::cout << "\n";
}
extern "C" int legacy_context_smoke(void);
int main() {
    assert(legacy_context_smoke());
    BlindingFactor blind(key(3));
    auto commitment=Commitment::Blinded(blind,123);
    emit("commitment",commitment.Serialized());
    auto kernel=Kernel::Create(blind,boost::none,1000,boost::none,{},boost::none);
    assert(Kernel::Deserialize(kernel.Serialized())==kernel);
    emit("kernel",kernel.Serialized());
    auto proof=Bulletproofs::Generate(123,key(3),key(5),key(7),ProofMessage(BigInt<20>(std::vector<uint8_t>(20,9))),{1,2,3});
    assert(Bulletproofs::BatchVerify({ProofData{commitment,proof,{1,2,3}}}));
    emit("rangeproof",proof->Serialized());
    StealthAddress address(PublicKey::From(key(11)),PublicKey::From(key(13)));
    assert(StealthAddress::Deserialize(address.Serialized())==address);
    emit("stealth",address.Serialized());
    MemMMR mmr; for(uint8_t i=0;i<5;++i) mmr.Add(std::vector<uint8_t>{i,uint8_t(i+1),uint8_t(i+2)});
    emit("mmr",mmr.Root().vec());
    assert(mmr.Root().ToHex()=="376ef1612abbb461ab78f317569c9a19d054f2c928c79410d50403564b91c5f7");
}
