#pragma once
class Kuribo; class JMapInfoIter;
namespace NativeOriginalKuribo { class Profile; }
namespace NativeCompositionGenerated {
void bindKuribo(Kuribo&,const JMapInfoIter&);
void finishKuribo(NativeOriginalKuribo::Profile&);
void requireKuriboProfile(const NativeOriginalKuribo::Profile*);
void requireKuriboActor(const Kuribo*);
// Registry authority used only by the real late native adapter, never by preflight.
void preflightKuriboReservation(int placementId);
void reserveKuribo(NativeOriginalKuribo::Profile&,int placementId);
void sealKuribo(NativeOriginalKuribo::Profile&);
}
