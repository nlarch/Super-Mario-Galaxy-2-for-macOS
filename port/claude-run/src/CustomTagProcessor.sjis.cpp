#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-oneup-msbt-v1/v1/CustomTagProcessor.cpp"
#include "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/scenario-super-spin-driver-v1/color-tag-v1/cpu-v1/include/NativeSourceColorPolicy.hpp"
#include "NativeNumberTag.hpp"
#include "NativePictureRender.hpp"
#include "Game/Screen/CustomTagProcessor.hpp"
#include "Game/Screen/ReplaceTagProcessor.hpp"
#include "Game/System/Language.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/MessageUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include "Game/Util/SystemUtil.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#ifdef PETARI_NATIVE
#include "MessageTextAdapters.hpp"
#include "native_stationed_profile.hpp"
#endif
#include <nw4r/lyt/material.h>
#include <nw4r/lyt/textBox.h>
#include <nw4r/ut/TextWriterBase.h>

extern "C" int petari_utf16_swprintf(PetariChar16*, size_t, const PetariChar16*, ...);

void CustomTagProcessor_FORCE_MATCH_SDATA2() {
    (void)1.0f;
    (void)0.0f;
    (void)0.5f;
    (void)3.0f;
    (void)2.0f;
    (void)255.0f;
    (void)nw4r::math::F_MAX;
    (void)-2.0f;
    (void)0.75f;
    (void)1.5f;
    (void)0.175f;
}

namespace {
    const f32 mRubyBaseLineOffset = 3.0f;
    const f32 mRubyCharSpace = 2.0f;
    const f32 mFontSizeOffset = 0.175f;
    const f32 mPictureFontOffset = -2.0f;
    const f32 mOffsetOffset = 0.0f;

    GXColor sTextColor[] = {{255, 255, 255, 255}, {220, 130, 130, 255}, {80, 170, 80, 255},   {80, 140, 210, 255},
                            {235, 200, 0, 255},   {180, 110, 200, 255}, {255, 190, 190, 255}, {110, 243, 70, 255},
                            {120, 255, 255, 255}, {255, 255, 80, 255},  {251, 188, 250, 255}, {190, 190, 200, 255}};
    GXColor sTextColorKorean[] = {{255, 255, 255, 255}, {230, 160, 0, 255},   {80, 170, 80, 255},   {80, 140, 210, 255},
                                  {235, 200, 0, 255},   {180, 110, 200, 255}, {255, 210, 80, 255},  {110, 243, 70, 255},
                                  {120, 255, 255, 255}, {255, 255, 80, 255},  {251, 188, 250, 255}, {190, 190, 200, 255}};

    u8 clampU8(s32 value) NO_INLINE;

    GXColor setGXColor(GXColorS10 color) {
        GXColor result;
        result.r = clampU8(color.r);
        result.g = clampU8(color.g);
        result.b = clampU8(color.b);
        result.a = clampU8(color.a);
        return result;
    }

    u8 clampU8(s32 value) {
        return value < 0 ? 0 : value > 255 ? 255 : value;
    }

    const GXColor& getTextColor(s32 index) NO_INLINE;

    const GXColor& getTextColor(s32 index) {
        return MR::getLanguage() == 0x49 ? sTextColorKorean[index] : sTextColor[index];
    }

    void setTextColor(nw4r::ut::TextWriterBase< PetariChar16 >* writer, s32 index) {
        GXColor color = getTextColor(index);
        color.a = writer->GetTextColor().a;
        writer->SetTextColor(color);
    }
}  // namespace

CustomTagAlphaCtrl::CustomTagAlphaCtrl() : mStartDelay(), mEndDelay(), mFrame() {
    mCharInterval = 0.0f;
    mFadeSpeed = 0.0f;
    mCharIndex = 0;
    mCharCount = 0;
    mWaitTime = 0;
    mEnabled = false;
}

void CustomTagAlphaCtrl::init(u32 count, f32 speed, f32 interval, s32 startDelay, s32 endDelay) {
    if (0.0f == speed) {
        mEnabled = false;
        return;
    }

    mEnabled = true;
    mFrame = -startDelay;
    mCharIndex = 0;
    mCharInterval = interval;
    mFadeSpeed = speed;
    mCharCount = count;
    mWaitTime = 0;
    mStartDelay = startDelay;
    mEndDelay = endDelay;
}

u8 CustomTagAlphaCtrl::alpha() const {
    if (mEnabled) {
        f32 value = mFadeSpeed * (mFrame - mWaitTime) - mCharIndex * mCharInterval;
        return 255.0f * std::max(0.0f, std::min(1.0f, value));
    }

    return 255;
}

void CustomTagAlphaCtrl::update() {
    s32 delay = mWaitTime + mEndDelay;
    mFrame = std::min(mFrame + 1, static_cast< s32 >((1.0f + mCharCount * mCharInterval) / mFadeSpeed) + delay);
}

bool CustomTagAlphaCtrl::isEnd() const {
    if (mEnabled) {
        s32 frame = mFrame;
        s32 delay = mWaitTime + mEndDelay;
        return frame >= static_cast< s32 >((1.0f + mCharCount * mCharInterval) / mFadeSpeed) + delay;
    }

    return true;
}

CustomTagProcessor::Impl::GroupFunctionInfo CustomTagProcessor::Impl::sGroupFunctionTable[] = {
    {1, &CustomTagProcessor::exeDisplayGroup},
    {2, &CustomTagProcessor::exeSoundGroup},
    {3, &CustomTagProcessor::exePictureGroup},
    {4, &CustomTagProcessor::exeFontSizeGroup},
    {5, &CustomTagProcessor::exeLocalizeGroup},
    {6, &CustomTagProcessor::exeNumberGroup},
    {7, &CustomTagProcessor::exeStringGroup},
    {255, &CustomTagProcessor::exeSystemGroup},
    {10, &CustomTagProcessor::exeFontGroup},
    {11, &CustomTagProcessor::exePatchimuGroup},
    {0, nullptr},
};

CustomTagProcessor::Impl::GroupFunctionInfo* CustomTagProcessor::Impl::findGroupFunctionInfo(int group) {
    GroupFunctionInfo* info = sGroupFunctionTable;
    while (info->mFunction) {
        if (info->mGroup == group) {
            return info;
        }

        info++;
    }

    return nullptr;
}

namespace nw4r {
    namespace ut {
        template <>
        f32 TextWriterBase< PetariChar16 >::PrintImpl(StreamType str, int length) {
            NW4R_POINTER_ASSERT_AT(308, this);
            NW4R_POINTER_ASSERT_AT(309, str);
            NW4R_POINTER_ASSERT_AT(310, GetFont());
            NW4R_MIN_ASSERT_AT(311, length, 0);
            f32 xOrigin = GetCursorX();
            f32 yOrigin = GetCursorY();
            const bool bUseLimit = (mWidthLimit < nw4r::math::F_MAX);
            const f32 orgCursorX = xOrigin;
            const f32 orgCursorY = yOrigin;
            f32 xCursorAdj = 0.0f;
            f32 yCursorAdj = 0.0f;
            f32 textWidth = 0;
            bool bCharSpace = false;
            StreamType prevStreamPos = str;
            StreamType prevNewLinePos = str;

            {
                textWidth = AdjustCursor(&xOrigin, &yOrigin, str, length);
                xCursorAdj = orgCursorX - GetCursorX();
                yCursorAdj = orgCursorY - GetCursorY();
            }

            PrintContext< CharType > context = {this, str, xOrigin, yOrigin, 0};
            CharStrmReader reader = GetFont()->GetCharStrmReader();
            reader.Set(str);

            CustomTagProcessor* processor = nullptr;
            const u8 alpha = GetAlpha();
            if (&mDefaultTagProcessor != mTagProcessor) {
                processor = static_cast< CustomTagProcessor* >(mTagProcessor);
                processor->reset(str);
            }

            for (CharCode code = reader.Next(); reinterpret_cast< StreamType >(reader.GetCurrentPos()) - str <= length;) {
                if (code < ' ')

                {
                    typename TagProcessor::Operation operation;
                    context.str = reinterpret_cast< StreamType >(reader.GetCurrentPos());
                    context.flags = 0;
                    context.flags |= bCharSpace ? 0 : CONTEXT_NO_CHAR_SPACE;

                    if (bUseLimit && (code != '\n') && (prevStreamPos != prevNewLinePos)) {
                        PrintContext< CharType > context2 = context;
                        TextWriterBase< CharType > myCopy = *this;
                        Rect rect;

                        context2.writer = &myCopy;
                        operation = mTagProcessor->CalcRect(&rect, code, &context2);

                        if ((rect.GetWidth() > 0.0f) && (myCopy.GetCursorX() - context.xOrigin > mWidthLimit)) {
                            code = '\n';
                            reader.Set(prevStreamPos);
                            continue;
                        }
                    }

                    operation = mTagProcessor->Process(code, &context);

                    if (operation == TagProcessor::OPERATION_NEXT_LINE) {
                        NW4R_POINTER_ASSERT_AT(378, context.str);

                        if (IsDrawFlagSet(HORIZONTAL_ALIGN_MASK, HORIZONTAL_ALIGN_CENTER)) {
                            const int remain = length - (context.str - str);
                            const f32 width = CalcLineWidth(context.str, remain);
                            const f32 offset = (textWidth - width) / 2;
                            SetCursorX(context.xOrigin + offset);
                        } else if (IsDrawFlagSet(HORIZONTAL_ALIGN_MASK, HORIZONTAL_ALIGN_RIGHT)) {
                            const int remain = length - (context.str - str);
                            const f32 width = CalcLineWidth(context.str, remain);
                            const f32 offset = textWidth - width;
                            SetCursorX(context.xOrigin + offset);
                        } else {
                            const f32 width = GetCursorX() - context.xOrigin;
                            textWidth = Max(textWidth, width);

                            SetCursorX(context.xOrigin);
                        }

                        if (bUseLimit) {
                            prevNewLinePos = reinterpret_cast< StreamType >(reader.GetCurrentPos());
                        }
                        bCharSpace = false;
                    } else if (operation == TagProcessor::OPERATION_NO_CHAR_SPACE) {
                        bCharSpace = false;
                    } else if (operation == TagProcessor::OPERATION_CHAR_SPACE) {
                        bCharSpace = true;
                    } else if (operation == TagProcessor::OPERATION_END_DRAW) {
                        break;
                    }

                    NW4R_POINTER_ASSERT_AT(423, context.str);
                    reader.Set(context.str);
                } else

                {
                    if (processor) {
                        SetAlpha(processor->mAlphaCtrl.alpha());
                        processor->mAlphaCtrl.mCharIndex++;
                    }

                    const f32 baseY = GetCursorY();

                    if (bUseLimit && (prevStreamPos != prevNewLinePos)) {
                        f32 baseX = GetCursorX();
                        f32 charSpace = bCharSpace ? GetCharSpace() : 0.0f;
                        f32 charWidth = IsWidthFixed() ? GetFixedWidth() : GetFont()->GetCharWidth(code) * GetScaleH();

                        if (baseX - xOrigin + charSpace + charWidth > mWidthLimit) {
                            code = '\n';
                            reader.Set(prevStreamPos);
                            continue;
                        }
                    }

                    if (bCharSpace) {
                        MoveCursorX(GetCharSpace());
                    }
                    bCharSpace = true;

                    {
                        const Font* pFont = GetFont();
                        const f32 adj = -pFont->GetBaselinePos() * GetScaleV();
                        MoveCursorY(adj);
                    }

                    CharWriter::Print(code);

                    if (processor) {
                        processor->mPreviousChar = code;
                    }

                    SetCursorY(baseY);
                }

                if (bUseLimit) {
                    prevStreamPos = reinterpret_cast< StreamType >(reader.GetCurrentPos());
                }

                code = reader.Next();
            }

            {
                const f32 width = GetCursorX() - context.xOrigin;
                textWidth = Max(textWidth, width);
            }

            if (IsDrawFlagSet(VERTICAL_ORIGIN_MASK, VERTICAL_ORIGIN_MIDDLE) || IsDrawFlagSet(VERTICAL_ORIGIN_MASK, VERTICAL_ORIGIN_BOTTOM)) {
                SetCursorY(orgCursorY);
            } else {
                MoveCursorY(yCursorAdj);
            }

            if (processor) {
                SetAlpha(alpha);
            }

            return textWidth;
        }
    }  // namespace ut
}  // namespace nw4r

namespace PetariNative {
static galaxy2::message::Tag numberContextTag(CustomTagProcessor* owner, CustomTagProcessor::ContextType* context) {
    using namespace galaxy2::message;
    if (!owner || !owner->mTextBox || !context || !context->writer)
        OSPanic(__FILE__,__LINE__,"MSBT control requires live TextBox/processor/context");
    auto* box=owner->mTextBox;
    const auto pointer=reinterpret_cast<std::uintptr_t>(context->str);
    const auto begin=reinterpret_cast<std::uintptr_t>(box->mTextBuf);
    const auto end=begin+(static_cast<std::size_t>(box->mTextLen)+1)*sizeof(std::uint16_t);
    if (!box->mTextBuf || box->mTextLen>box->GetStringBufferLength() || pointer<begin || pointer>=end || (pointer-begin)%2)
        OSPanic(__FILE__,__LINE__,"MSBT control outside its owning TextBox");
    Tag tag;
    if (tag.init(Format::MsbtHost,reinterpret_cast<const std::uint16_t*>(context->str),(end-pointer)/2)!=Status::Ok)
        OSPanic(__FILE__,__LINE__,"MSBT control header/payload is truncated");
    return tag;
}

galaxy2::message::Status setMsbtArgNumber(std::uint16_t* units,std::size_t count,
    std::int32_t number,std::int32_t index,std::size_t& changed) {
    using namespace galaxy2::message;
    changed=0;
    if (!units || !count) return Status::InvalidArgument;
    const Text text{units,count,Format::MsbtHost};
    std::size_t offset=0;
    while (changed<4) {
        Token token;
        const auto status=readToken(text,offset,token);
        if (status==Status::Terminator) return Status::Ok;
        if (status!=Status::Ok) return status;
        if (token.kind==TokenKind::Tag && token.tag.getGroup()==6) {
            if (token.tag.getParamLength()!=8) return Status::MalformedTag;
            std::uint32_t argument=0;
            if (token.tag.getParam32(1,argument)!=Status::Ok) return Status::MalformedTag;
            if (argument==static_cast<std::uint32_t>(index)) {
                const auto value=static_cast<std::uint32_t>(number);
                units[offset+4]=static_cast<std::uint16_t>(value>>16);
                units[offset+5]=static_cast<std::uint16_t>(value);
                ++changed;
            }
        } else if (token.kind==TokenKind::Character && token.code==0x1a) return Status::WrongMarker;
        offset+=token.consumedUnits;
    }
    return Status::Ok;
}

CustomTagProcessor::Operation processMsbtNumber(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context) {
    using namespace galaxy2::message;
    const auto tag=numberContextTag(owner,context);
    if (tag.getGroup()!=6 || tag.getParamLength()!=8)
        OSPanic(__FILE__,__LINE__,"MSBT Number requires group6/paramBytes8");
    std::uint32_t bits=0;
    if (tag.getParam32(0,bits)!=Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT Number value missing");
    std::int32_t number=0;
    static_assert(sizeof(number)==sizeof(bits),"MSBT number width");
    std::memcpy(&number,&bits,sizeof(number));
    if (!owner->mNoCharSpace && !(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());
    // Source NumberGroup80469CE0 has the same fallthrough as Macio. Each
    // optional padded format is overwritten by the final %d before writeString.
    // Sixteen units hold every signed32 result; use the actual host capacity.
    PetariChar16 string[16];
    switch (tag.getTag()) {
    case 5: petari_utf16_swprintf(string,16,u"%02d",number); [[fallthrough]];
    case 6: petari_utf16_swprintf(string,16,u"%03d",number); [[fallthrough]];
    case 7: petari_utf16_swprintf(string,16,u"%04d",number); [[fallthrough]];
    case 8: petari_utf16_swprintf(string,16,u"%05d",number); [[fallthrough]];
    case 9: petari_utf16_swprintf(string,16,u"%06d",number); [[fallthrough]];
    default: petari_utf16_swprintf(string,16,u"%d",number);
    }
    owner->writeString(rect,string,context);
    context->str+=tag.getSkipLength();
    return CustomTagProcessor::OPERATION_DEFAULT;
}

static CustomTagProcessor::Operation processMsbtColor(CustomTagProcessor* owner,nw4r::ut::Rect* rect,
        CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {
    using namespace NativeSourceColorPolicy;
    std::uint16_t value=0;
    if(tag.getParam16(0,value)!=galaxy2::message::Status::Ok ||
       !(tag.getGroup()==0&&tag.getTag()==3&&tag.getParamLength()==2&&(value<8||value==0xffffu)))
        OSPanic(__FILE__,__LINE__,"MSBT source color requires group0/tag3/paramBytes2 and value1 or65535");
    // Real owner/context/buffer bounds were checked by numberContextTag.
    // Source generic spacing precedes Shadow and measurement short-circuits.
    if(preSpacing(owner->mNoCharSpace,context->flags))
        context->writer->MoveCursorX(context->writer->GetCharSpace());
    if(mutatesColor(owner->mIsShadow,rect!=nullptr)) {
        const unsigned selected=index(value,owner->mIsInfo);
        owner->mColorIndex=selected;
        if(!selected) {
            context->writer->SetColorMapping(owner->mColorMappingMin,owner->mColorMappingMax);
        } else {
            const auto rgb=palette[selected];
            const auto minimum=withAlpha(rgb,owner->mColorMappingMin.a);
            context->writer->SetColorMapping(GXColor{minimum.r,minimum.g,minimum.b,minimum.a},
                                             GXColor{rgb.r,rgb.g,rgb.b,rgb.a});
        }
        context->writer->SetupGX();
        const auto text=withAlpha(palette[selected],context->writer->GetTextColor().a);
        context->writer->SetTextColor(GXColor{text.r,text.g,text.b,text.a});
    }
    context->str+=tag.getSkipLength();
    return CustomTagProcessor::OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation processMsbtDisplay(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {
    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());
    CustomTagProcessor::Operation operation=CustomTagProcessor::OPERATION_NO_CHAR_SPACE;
    if(tag.getTag()==0){
        std::uint16_t frames=0;
        if(tag.getParam16(0,frames)!=galaxy2::message::Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT wait parameter missing");
        if(!rect) owner->mAlphaCtrl.mWaitTime+=frames;
    } else if(tag.getTag()==1) operation=CustomTagProcessor::OPERATION_END_DRAW;
    else if(tag.getTag()==2||tag.getTag()==3) OSPanic(__FILE__,__LINE__,"MSBT display offset/center not ported: tag=%u",unsigned(tag.getTag()));
    context->str+=tag.getSkipLength();
    return operation;
}

CustomTagProcessor::Operation processMsbtLocalize(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {
    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());
    PetariChar16 string[64]={0};
    if(tag.getTag()==0){
        std::uint8_t form=0;
        if(tag.getParam8(0,form)!=galaxy2::message::Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT player name form missing");
        ReplaceTagProcessor::exeLocalizeGroupPlayerName(string,form);
    }
    owner->writeString(rect,string,context);
    context->str+=tag.getSkipLength();
    return CustomTagProcessor::OPERATION_DEFAULT;
}

CustomTagProcessor::Operation processMsbtSound(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {
    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());
    if(!rect&&!owner->mIsText&&owner->mAlphaCtrl.alpha()){
        const u8 mask=static_cast<u8>(1<<owner->mSoundIndex);
        if(mask!=static_cast<u8>(owner->mPlayedSounds&mask)){
            char name[256]={0};std::uint16_t bytes=0;
            if(tag.getTag()!=0||tag.getParam16(0,bytes)!=galaxy2::message::Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT sound tag not ported: tag=%u",unsigned(tag.getTag()));
            const std::size_t n=bytes/2<255?bytes/2:255;
            for(std::size_t i=0;i<n;++i){std::uint16_t c=0;if(tag.getParam16(1+i,c)!=galaxy2::message::Status::Ok)break;name[i]=char(c);}
            MR::startSystemSE(name,-1,-1);
            owner->mPlayedSounds|=mask;
        }
        owner->mSoundIndex++;
    }
    context->str+=tag.getSkipLength();
    return CustomTagProcessor::OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation processMsbtFontSize(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {
    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());
    const unsigned t=tag.getTag();
    if(t<=2){
        const f32 f=t==0?0.75f:(t==2?1.5f:1.0f);
        if(!rect) context->writer->SetFontSize(f*owner->mFontWidth,f*owner->mFontHeight);
        else context->writer->SetFontSize(f*owner->mFontWidth,owner->mFontHeight);
    }
    context->str+=tag.getSkipLength();
    return CustomTagProcessor::OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {
    using namespace galaxy2::message;
    if(!owner||!owner->mTextBox||!context||!context->writer)
        OSPanic(__FILE__,__LINE__,"MSBT picture requires live TextBox/processor/context");
    auto* box=owner->mTextBox;
    const auto pointer=reinterpret_cast<std::uintptr_t>(context->str);
    const auto begin=reinterpret_cast<std::uintptr_t>(box->mTextBuf);
    const auto end=begin+(static_cast<std::size_t>(box->mTextLen)+1)*sizeof(std::uint16_t);
    if(!box->mTextBuf||box->mTextLen>box->GetStringBufferLength()||pointer<begin||pointer>=end||(pointer-begin)%sizeof(std::uint16_t))
        OSPanic(__FILE__,__LINE__,"MSBT picture context is outside its owning TextBox");
    Tag tag;
    const auto status=tag.init(Format::MsbtHost,reinterpret_cast<const std::uint16_t*>(context->str),(end-pointer)/2);
    if(status!=Status::Ok||tag.getGroup()!=3||tag.getParamLength()!=2)
        OSPanic(__FILE__,__LINE__,"MSBT picture requires bounded group3/paramBytes2: group=%u tag=%u",unsigned(tag.getGroup()),unsigned(tag.getTag()));
    std::uint16_t parameter=0;
    if(tag.getParam16(0,parameter)!=Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT picture parameter missing");
    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());
    nw4r::ut::TextWriterBase<PetariChar16> writer=*context->writer;
    writer.SetFont(pictureFont);
    const PetariChar16 picture=static_cast<PetariChar16>(parameter+0x30u);
    const f32 width=writer.CalcStringWidth(&picture,1)+writer.GetCharSpace();
    context->writer->MoveCursorX(width);
    if(rect) {
        rect->right=rect->left+width;
        rect->SetHeight(writer.GetFontHeight()+writer.GetLineSpace());
    } else {
        if(!owner->mIsShadow) {
            writer.ResetColorMapping();writer.SetupGX();
            if(owner->mColorIndex) ::setTextColor(&writer,0);
        }
        // G2 80469478..84: -fontAscent only, no G1 constant -2 offset.
        writer.MoveCursorY(-writer.GetFontAscent());
        writer.Print(&picture,1);
        if(!owner->mIsShadow) context->writer->SetupGX();
    }
    context->str+=tag.getSkipLength();
    return CustomTagProcessor::OPERATION_DEFAULT;
}
}

CustomTagProcessor::CustomTagProcessor(nw4r::lyt::TextBox* textBox)
    : mAlphaCtrl(), mPlayedSounds(), mColorMappingMin(::setGXColor(textBox->GetMaterial()->GetTevColor(0))),
      mColorMappingMax(::setGXColor(textBox->GetMaterial()->GetTevColor(1))) {
    mRubyFontWidth = 0.5f * textBox->mFontSize.width;
    mRubyFontHeight = 0.5f * textBox->mFontSize.height;
    mFontWidth = textBox->mFontSize.width;
    mFontHeight = textBox->mFontSize.height;
    mPreviousChar = 0;
    mIsShadow = false;
    mIsText = false;
    mIsInfo = false;
    mNoCharSpace = false;
    mTextBox = textBox;
}

CustomTagProcessor::Operation CustomTagProcessor::CalcRect(nw4r::ut::Rect* rect, u16 code, ContextType* context) {
#ifdef PETARI_NATIVE
    if (NativeStationedG2::active() && (code==0xe || code==0xf || code==0x1a)) {
        if(code!=0xe) OSPanic(__FILE__,__LINE__,"Unsupported MSBT/BMG control in SB4 TextBox: %u",unsigned(code));
        const auto sourceTag=PetariNative::numberContextTag(this,context);
        if(sourceTag.getGroup()==0)
            return PetariNative::processMsbtColor(this,rect,context,sourceTag);
        if(sourceTag.getGroup()==6)
            return PetariNative::processMsbtNumber(this,rect,context);
        if(sourceTag.getGroup()==1)
            return PetariNative::processMsbtDisplay(this,rect,context,sourceTag);
        if(sourceTag.getGroup()==2)
            return PetariNative::processMsbtSound(this,rect,context,sourceTag);
        if(sourceTag.getGroup()==4)
            return PetariNative::processMsbtFontSize(this,rect,context,sourceTag);
        if(sourceTag.getGroup()==5)
            return PetariNative::processMsbtLocalize(this,rect,context,sourceTag);
        return PetariNative::processMsbtPicture(this,rect,context,*MR::getPictureFontNW4R());
    }
#endif
    if (isIgnoreTag(code, context)) {
        return MessageTagSkipTagProcessor::CalcRect(rect, code, context);
    }

    if (!mNoCharSpace && !(context->flags & 1)) {
        context->writer->MoveCursorX(context->writer->GetCharSpace());
    }

    MessageEditorMessageTag tag(context);
    Operation operation = OPERATION_DEFAULT;
    Impl::GroupFunctionInfo* info = Impl::findGroupFunctionInfo(tag.getGroup());
    if (info) {
        operation = (this->*info->mFunction)(rect, tag, context);
    }

    context->str += tag.getSkipLength();
    return operation;
}

CustomTagProcessor::Operation CustomTagProcessor::Process(u16 code, ContextType* context) {
#ifdef PETARI_NATIVE
    if (NativeStationedG2::active() && (code==0xe || code==0xf || code==0x1a)) {
        if(code!=0xe) OSPanic(__FILE__,__LINE__,"Unsupported MSBT/BMG control in SB4 TextBox: %u",unsigned(code));
        const auto sourceTag=PetariNative::numberContextTag(this,context);
        if(sourceTag.getGroup()==0)
            return PetariNative::processMsbtColor(this,nullptr,context,sourceTag);
        if(sourceTag.getGroup()==6)
            return PetariNative::processMsbtNumber(this,nullptr,context);
        if(sourceTag.getGroup()==1)
            return PetariNative::processMsbtDisplay(this,nullptr,context,sourceTag);
        if(sourceTag.getGroup()==2)
            return PetariNative::processMsbtSound(this,nullptr,context,sourceTag);
        if(sourceTag.getGroup()==4)
            return PetariNative::processMsbtFontSize(this,nullptr,context,sourceTag);
        if(sourceTag.getGroup()==5)
            return PetariNative::processMsbtLocalize(this,nullptr,context,sourceTag);
        return PetariNative::processMsbtPicture(this,nullptr,context,*MR::getPictureFontNW4R());
    }
#endif
    if (isIgnoreTag(code, context)) {
        return MessageTagSkipTagProcessor::Process(code, context);
    }

    if (!mNoCharSpace && !(context->flags & 1)) {
        context->writer->MoveCursorX(context->writer->GetCharSpace());
    }

    MessageEditorMessageTag tag(context);
    Operation operation = OPERATION_DEFAULT;
    Impl::GroupFunctionInfo* info = Impl::findGroupFunctionInfo(tag.getGroup());
    if (info) {
        operation = (this->*info->mFunction)(nullptr, tag, context);
    }

    context->str += tag.getSkipLength();
    return operation;
}

void CustomTagProcessor::setArgNumber(s32 number, s32 index) {
    if (NativeStationedG2::active()) {
        if (!mTextBox || !mTextBox->mTextBuf || mTextBox->mTextLen>mTextBox->GetStringBufferLength())
            OSPanic(__FILE__,__LINE__,"MSBT setArgNumber requires owning TextBox");
        std::size_t changed=0;
        const auto status=PetariNative::setMsbtArgNumber(reinterpret_cast<std::uint16_t*>(mTextBox->mTextBuf),
            static_cast<std::size_t>(mTextBox->mTextLen)+1,number,index,changed);
        if (status!=galaxy2::message::Status::Ok)
            OSPanic(__FILE__,__LINE__,"MSBT setArgNumber refused: status=%u",unsigned(status));
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        MessageEditorMessageTag tag = getReplaceTag(mTextBox->mTextBuf, 6, index, i);
        if (!tag.mMessage) {
            break;
        }

#ifdef PETARI_NATIVE
        tag.setParam32(0, number);
#else
        *reinterpret_cast< s32* >(tag.getParamPtr(0)) = number;
#endif
    }
}

void CustomTagProcessor::setArgString(const PetariChar16* string, s32 index) {
    for (s32 i = 0; i < 4; i++) {
        MessageEditorMessageTag tag = getReplaceTag(mTextBox->mTextBuf, 7, index, i);
        if (!tag.mMessage) {
            break;
        }

#ifdef PETARI_NATIVE
        tag.setArgString(string);
#else
        *reinterpret_cast< const PetariChar16** >(tag.getParamPtr(0)) = string;
#endif
    }
}

void CustomTagProcessor::initAlpha(f32 speed, f32 interval, s32 startDelay, s32 endDelay) {
    mAlphaCtrl.init(mTextBox->mTextLen, speed, interval, startDelay, endDelay);
    mPlayedSounds = 0;
    mSoundIndex = 0;
    mColorIndex = 0;
}

void CustomTagProcessor::reset(const PetariChar16* string) {
#ifdef PETARI_NATIVE
    if(NativeStationedG2::active() && !mTextBox)
        OSPanic(__FILE__,__LINE__,"MSBT reset requires actual TextBox before owner buffer read");
#endif
    if (mTextBox->mTextBuf != string) {
        return;
    }
#ifdef PETARI_NATIVE
    if(NativeStationedG2::active()) {
        auto* material=mTextBox->GetMaterial();
        if(!material) OSPanic(__FILE__,__LINE__,"MSBT reset requires actual TextBox material before mapping refresh");
        const GXColor minimum=::setGXColor(material->GetTevColor(0));
        const GXColor maximum=::setGXColor(material->GetTevColor(1));
        mColorMappingMin=minimum;
        mColorMappingMax=maximum;
    }
#endif

    mSoundIndex = 0;
    mColorIndex = 0;
    mAlphaCtrl.mWaitTime = 0;
    mAlphaCtrl.mCharIndex = 0;
    mPreviousChar = 0;
}

MessageEditorMessageTag CustomTagProcessor::getReplaceTag(const PetariChar16* string, s32 group, s32 index, s32 occurrence) const {
#ifdef PETARI_NATIVE
    if(PetariNative::rejectMsbtSemanticTags(string,"Custom getReplaceTag"))
        return MessageEditorMessageTag(static_cast<const PetariChar16*>(nullptr));
#endif
    while (*string) {
        if (*string == 0x1A) {
            string++;
            MessageEditorMessageTag tag(string);
            string += tag.getSkipLength();
            s32 tagGroup = tag.getGroup();
            if (tagGroup == group && index == tag.getParam32(1)) {
                if (occurrence == 0) {
                    return tag;
                }

                occurrence--;
            }
        } else {
            string++;
        }
    }

    return MessageEditorMessageTag(static_cast< const PetariChar16* >(nullptr));
}

bool CustomTagProcessor::isIgnoreTag(u16 code, ContextType* context) const {
    if (code != 0x1A) {
        return true;
    }

    MessageEditorMessageTag tag(context);
    return !Impl::findGroupFunctionInfo(tag.getGroup());
}

bool CustomTagProcessor::writeString(nw4r::ut::Rect* rect, const PetariChar16* string, ContextType* context) {
    nw4r::ut::TextWriterBase< PetariChar16 >* writer = context->writer;
    if (!string) {
        return false;
    }

    if (!rect) {
        writer->MoveCursorY(-writer->GetFontAscent());
        writer->Print(string, MR::getStringLengthWithMessageTag(string));
        writer->MoveCursorY(writer->GetFontAscent());
    } else {
        nw4r::ut::TextWriterBase< PetariChar16 > copy = *writer;
        f32 x = copy.GetCursorX();
        f32 y = copy.GetCursorY();
        copy.CalcStringRect(rect, string, MR::getStringLengthWithMessageTag(string));
        context->writer->MoveCursorX(rect->GetWidth());
        context->writer->MoveCursorY(rect->GetHeight() - copy.GetFontHeight());
        rect->left += x;
        rect->right += x;
        rect->top += y;
        rect->bottom += y;
    }

    return true;
}

CustomTagProcessor::Operation CustomTagProcessor::exeDisplayGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    switch (tag.getTag()) {
    case 0:
        return exeDisplayGroupWait(rect, tag.getParam16(0), context);
    case 2:
        return exeDisplayGroupOffset(rect, tag, context);
    case 3:
        return exeDisplayGroupCenter(rect, tag, context);
    case 1:
        return OPERATION_END_DRAW;
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeSoundGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    if (rect || mIsText || !mAlphaCtrl.alpha()) {
        return OPERATION_NO_CHAR_SPACE;
    }

    u8 mask = 1 << mSoundIndex;

    if (mask != static_cast< u8 >(mPlayedSounds & mask)) {
        char name[256];
        MR::convertUTF16ToASCII(name, tag.getParamPtr(0), static_cast< s32 >(tag.getParamLength()) / 2 + 1);
        MR::startSystemSE(name, -1, -1);
        mPlayedSounds |= static_cast< u8 >(1 << mSoundIndex);
    }

    mSoundIndex++;
    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exePictureGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    nw4r::ut::TextWriterBase< PetariChar16 > writer = *context->writer;
    writer.SetFont(*MR::getPictureFontNW4R());
    PetariChar16 picture = tag.getTag() + u'0';
    f32 width = writer.CalcStringWidth(&picture, 1) + writer.GetCharSpace();
    context->writer->MoveCursorX(width);

    if (rect) {
        rect->right = rect->left + width;
        rect->SetHeight(writer.GetFontHeight() + writer.GetLineSpace());
    } else {
        if (!mIsShadow) {
            writer.ResetColorMapping();
            writer.SetupGX();
            if (mColorIndex) {
                ::setTextColor(&writer, 0);
            }
        }

        writer.MoveCursorY(mPictureFontOffset + -writer.GetFontAscent());
        writer.Print(&picture, 1);
        if (!mIsShadow) {
            context->writer->SetupGX();
        }
    }

    return OPERATION_DEFAULT;
}

CustomTagProcessor::Operation CustomTagProcessor::exeFontSizeGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    nw4r::ut::TextWriterBase< PetariChar16 >* writer = context->writer;
    switch (tag.getTag()) {
    case 0:
        writer->SetFontSize(0.75f * mFontWidth, 0.75f * mFontHeight);
        break;
    case 1:
        writer->SetFontSize(mFontWidth, mFontHeight);
        break;
    case 2:
        writer->SetFontSize(1.5f * mFontWidth, 1.5f * mFontHeight);
        break;
    }

    switch (tag.getTag()) {
    case 2:
        if (mTextBox->GetTextPositionV() != 0) {
            writer->MoveCursorY(mFontSizeOffset * mFontHeight);
        }
        break;
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeSystemGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    switch (tag.getTag()) {
    case 0:
        return exeSystemGroupColor(rect, tag.getParam8(0), context);
    case 2:
        return exeSystemGroupRuby(rect, tag, context);
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeLocalizeGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    PetariChar16 string[32];
    ReplaceTagProcessor::exeLocalizeGroup(string, tag);
    writeString(rect, string, context);
    return OPERATION_DEFAULT;
}

CustomTagProcessor::Operation CustomTagProcessor::exeNumberGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    PetariChar16 string[16];
#ifdef PETARI_NATIVE
    s32 number = tag.getParam32(0);
#else
    s32 number = *reinterpret_cast< s32* >(tag.getParamPtr(0));
#endif
    switch (tag.getTag()) {
    case 5:
        petari_utf16_swprintf(string, 256, u"%02d", number);
    case 6:
        petari_utf16_swprintf(string, 256, u"%03d", number);
    case 7:
        petari_utf16_swprintf(string, 256, u"%04d", number);
    case 8:
        petari_utf16_swprintf(string, 256, u"%05d", number);
    case 9:
        petari_utf16_swprintf(string, 256, u"%06d", number);
    default:
        petari_utf16_swprintf(string, 256, u"%d", number);
    }

    writeString(rect, string, context);
    return OPERATION_DEFAULT;
}

CustomTagProcessor::Operation CustomTagProcessor::exeStringGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
#ifdef PETARI_NATIVE
    const PetariChar16* pString = tag.getArgString();
    if (pString == nullptr) {
        return OPERATION_DEFAULT;
    }

    writeString(rect, pString, context);
#else
    if (!*reinterpret_cast< const u8* >(tag.getParamPtr(0))) {
        return OPERATION_DEFAULT;
    }

    writeString(rect, *reinterpret_cast< const PetariChar16** >(tag.getParamPtr(0)), context);
#endif
    return OPERATION_DEFAULT;
}

CustomTagProcessor::Operation CustomTagProcessor::exeSystemGroupColor(nw4r::ut::Rect* rect, int index, ContextType* context) {
    if (mIsShadow) {
        return OPERATION_NO_CHAR_SPACE;
    }

    if (mIsInfo && index >= 1 && index < 6) {
        index += 5;
    }

    if (!rect) {
        mColorIndex = index;
        if (index == 0) {
            context->writer->SetColorMapping(mColorMappingMin, mColorMappingMax);
        } else {
            GXColor color = ::getTextColor(index);
            color.a = mColorMappingMin.a;
            context->writer->SetColorMapping(color, ::getTextColor(index));
        }

        context->writer->SetupGX();
        ::setTextColor(context->writer, index);
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeSystemGroupRuby(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    if (MR::getLanguage() != 0x10) {
        return OPERATION_NO_CHAR_SPACE;
    }

    s32 baseLength = tag.getParam8(0);
    const PetariChar16* rubyText = tag.getParamPtr(1);
    s32 rubyLength = (tag.getParamLength() - 2) / sizeof(PetariChar16);
    PetariChar16 ruby[32];
    MR::copyMemory(ruby, rubyText, rubyLength * sizeof(PetariChar16));
    ruby[rubyLength] = u'\0';
    PetariChar16 base[32];
    MR::copyMemory(base, context->str + tag.getTagLength() / 2, baseLength * sizeof(PetariChar16));
    base[baseLength] = u'\0';
    nw4r::ut::TextWriterBase< PetariChar16 >* writer = context->writer;
    writer->GetDrawFlag();
    writer->GetCharSpace();
    nw4r::ut::TextWriterBase< PetariChar16 > rubyWriter = *writer;
    rubyWriter.SetDrawFlag(nw4r::ut::TextWriterBase< PetariChar16 >::VERTICAL_ORIGIN_BASELINE);
    rubyWriter.SetLineSpace(0.0f);
    rubyWriter.SetCharSpace(mRubyCharSpace);
    rubyWriter.SetFontSize(mRubyFontWidth, mRubyFontHeight);
    rubyWriter.SetTagProcessor(this);
    f32 baseWidth = writer->CalcStringWidth(base, baseLength);
    f32 rubyWidth = rubyWriter.CalcStringWidth(ruby, rubyLength);
    if (!rect) {
        f32 extraWidth = baseWidth - rubyWidth;
        if (extraWidth > 0.0f) {
            f32 space = extraWidth / (rubyLength + 1);
            rubyWriter.MoveCursorX(space);
            rubyWriter.SetCharSpace(mRubyCharSpace + space);
        } else {
            rubyWriter.MoveCursorX(extraWidth / 2.0f);
        }

        rubyWriter.MoveCursorY(mRubyBaseLineOffset + -writer->GetFontAscent());
        CustomTagAlphaCtrl alpha = mAlphaCtrl;
        s32 index = rubyLength * alpha.mCharIndex / baseLength;
        f32 interval = (baseLength * alpha.mCharInterval) / rubyLength;
        mAlphaCtrl.mCharInterval = interval;
        mAlphaCtrl.mCharIndex = index;
        rubyWriter.Print(ruby, rubyLength);
        mAlphaCtrl = alpha;
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeDisplayGroupWait(nw4r::ut::Rect* rect, u16 frames, ContextType* context) {
    if (!rect) {
        mAlphaCtrl.mWaitTime += frames;
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeDisplayGroupOffset(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag,
                                                                        ContextType* context) {
    nw4r::ut::TextWriterBase< PetariChar16 >* writer = context->writer;
    const PetariChar16* string = context->str + tag.getSkipLength();
    nw4r::ut::Rect bounds;
    if (mTextBox->GetTextPositionV() == 0) {
        writer->CalcStringRect(&bounds, string, MR::getStringLengthWithMessageTag(string));
        writer->MoveCursorY((mTextBox->mSize.height - bounds.GetHeight()) / 2.0f);
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeDisplayGroupCenter(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag,
                                                                        ContextType* context) {
    nw4r::ut::TextWriterBase< PetariChar16 > writer = *context->writer;
    const PetariChar16* string = context->str + tag.getSkipLength();
    nw4r::ut::Rect bounds;
    writer.CalcStringRect(&bounds, string, MR::getStringLengthWithMessageTag(string));
    f32 offset = (mTextBox->mSize.width - bounds.GetWidth()) / 2.0f;
    context->writer->MoveCursorX(offset);
    context->xOrigin += offset;
    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exeFontGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    nw4r::ut::TextWriterBase< PetariChar16 > writer = *context->writer;
    writer.SetFont(*MR::getNumberFontNW4R());
    const PetariChar16* string = tag.getParamPtr(0);
    s32 length = static_cast< s32 >(tag.getParamLength()) / 2;
    f32 width = writer.CalcStringWidth(string, length) + writer.GetCharSpace();
    context->writer->MoveCursorX(width);
    if (rect) {
        rect->right = rect->left + width;
        rect->SetHeight(writer.GetFontHeight() + writer.GetLineSpace());
    } else {
        f32 offset = -writer.GetFontAscent();
        if (!mIsShadow) {
            writer.ResetColorMapping();
            writer.SetupGX();
            ::setTextColor(&writer, 0);
        }

        writer.MoveCursorY(offset);
        writer.Print(string, length);
        if (!mIsShadow) {
            context->writer->SetupGX();
        }
    }

    return OPERATION_NO_CHAR_SPACE;
}

CustomTagProcessor::Operation CustomTagProcessor::exePatchimuGroup(nw4r::ut::Rect* rect, const MessageEditorMessageTag& tag, ContextType* context) {
    PetariChar16 string[16] = {};
    PetariChar16* out = string;
    bool hasPatchim = true;
    if (mPreviousChar >= u'0' && mPreviousChar < u'9') {
        if (mPreviousChar == u'3' || mPreviousChar == u'6') {
            hasPatchim = true;
        } else {
            hasPatchim = false;
        }
    } else if (mPreviousChar >= 0xAC00) {
        int patchim = (mPreviousChar - 0xAC00) % 28;
        hasPatchim = patchim != 0;
        if (tag.getTag() == 4 && patchim == 8) {
            hasPatchim = false;
        }
    }

    switch (tag.getTag()) {
    case 0:
        *out++ = hasPatchim ? 0xC740 : 0xB294;
        break;
    case 1:
        *out++ = hasPatchim ? 0xC744 : 0xB97C;
        break;
    case 2:
        *out++ = hasPatchim ? 0xC774 : 0xAC00;
        break;
    case 3:
        *out++ = hasPatchim ? 0xACFC : 0xC640;
        break;
    case 4:
        if (hasPatchim) {
            *out++ = 0xC73C;
        } else {
            return OPERATION_NO_CHAR_SPACE;
        }
        break;
    case 5:
        *out++ = hasPatchim ? 0xBEC6 : 0xBEDF;
        break;
    case 6:
        if (hasPatchim) {
            *out++ = 0xC774;
        } else {
            return OPERATION_NO_CHAR_SPACE;
        }
        break;
    }

    *out = u'\0';
    writeString(rect, string, context);
    return OPERATION_DEFAULT;
}

CustomTagProcessor::~CustomTagProcessor() {
}
