---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800024b0
nome: FromXml
assinatura: "int FromXml(GridParameters * this, basic_string<char,std::char_traits<char>,std::allocator<char>_> param_1)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800024b0"
---

# LayoutParameters :: FromXml @ 0x1800024b0

## Xrefs de entrada

- 18000ced8  DATA  from <data>
- 180012174  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- 180002270  FUN_180002270
- 180002f20  FUN_180002f20
- 1800080e4  FUN_1800080e4
- 180008120  free
- 1800081c0  __security_check_cookie
- EXTERNAL:00000032  setErrorHandler
- EXTERNAL:00000043  Initialize
- EXTERNAL:00000044  Terminate
- EXTERNAL:0000004a  HandlerBase
- EXTERNAL:0000004c  MemBufInputSource
- EXTERNAL:0000004d  ~MemBufInputSource
- EXTERNAL:0000004f  parse
- EXTERNAL:00000051  XercesDOMParser
- EXTERNAL:00000053  operator_new
- EXTERNAL:0000009a  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: int __cdecl LayoutParameters::GridParameters::FromXml(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> >) __ptr64 */

int __thiscall LayoutParameters::GridParameters::FromXml(GridParameters *this,longlong *param_2)

{
  ulonglong *puVar1;
  void *pvVar2;
  XercesDOMParser *this_00;
  HandlerBase *this_01;
  void *_Memory;
  longlong *plVar3;
  HandlerBase *pHVar4;
  undefined1 auStackY_128 [32];
  MemBufInputSource local_c8 [80];
  longlong *local_78;
  ulonglong local_30;
  
                    /* 0x24b0  5
                       ?FromXml@GridParameters@LayoutParameters@@QEAAHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  local_30 = DAT_180011040 ^ (ulonglong)auStackY_128;
  local_78 = param_2;
  xercesc_3_2::XMLPlatformUtils::Initialize
            ((char *)fgXercescDefaultLocale_exref,(char *)0x0,(PanicHandler *)0x0,
             (MemoryManager *)0x0);
  this_00 = xercesc_3_2::XMemory::operator_new(0xd8);
  if (this_00 == (XercesDOMParser *)0x0) {
    this_00 = (XercesDOMParser *)0x0;
  }
  else {
    xercesc_3_2::XercesDOMParser::XercesDOMParser
              (this_00,(XMLValidator *)0x0,*(MemoryManager **)fgMemoryManager_exref,
               (XMLGrammarPool *)0x0);
    *(undefined ***)this_00 = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(this_00 + 8) = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(this_00 + 0x10) = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(this_00 + 0x18) = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(this_00 + 0x20) = xercesc_3_2::XercesDOMParser::vftable;
  }
  this_01 = (HandlerBase *)FUN_1800080e4(0x20);
  if (this_01 == (HandlerBase *)0x0) {
    this_01 = (HandlerBase *)0x0;
  }
  else {
    xercesc_3_2::HandlerBase::HandlerBase(this_01);
    *(undefined ***)this_01 = xercesc_3_2::HandlerBase::vftable;
    *(undefined ***)(this_01 + 8) = xercesc_3_2::HandlerBase::vftable;
    *(undefined ***)(this_01 + 0x10) = xercesc_3_2::HandlerBase::vftable;
    *(undefined ***)(this_01 + 0x18) = xercesc_3_2::HandlerBase::vftable;
  }
  pHVar4 = this_01 + 0x18;
  if (this_01 == (HandlerBase *)0x0) {
    pHVar4 = (HandlerBase *)0x0;
  }
  xercesc_3_2::XercesDOMParser::setErrorHandler(this_00,(ErrorHandler *)pHVar4);
  puVar1 = (ulonglong *)(param_2 + 3);
  plVar3 = param_2;
  if (0xf < *puVar1) {
    plVar3 = (longlong *)*param_2;
  }
  xercesc_3_2::MemBufInputSource::MemBufInputSource
            (local_c8,(uchar *)plVar3,param_2[2],(wchar_t *)0x0,false,
             *(MemoryManager **)fgMemoryManager_exref);
  xercesc_3_2::AbstractDOMParser::parse((AbstractDOMParser *)this_00,(InputSource *)local_c8);
  xercesc_3_2::MemBufInputSource::~MemBufInputSource(local_c8);
  FUN_180002f20((AbstractDOMParser *)this_00,this);
  if (this_00 != (XercesDOMParser *)0x0) {
    (*(code *)**(undefined8 **)this_00)(this_00,1);
  }
  if (pHVar4 != (HandlerBase *)0x0) {
    (*(code *)**(undefined8 **)pHVar4)(pHVar4,1);
  }
  xercesc_3_2::XMLPlatformUtils::Terminate();
  if (0xf < *puVar1) {
    pvVar2 = (void *)*param_2;
    _Memory = pvVar2;
    if ((0xfff < *puVar1 + 1) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  param_2[2] = 0;
  *puVar1 = 0xf;
  *(undefined1 *)param_2 = 0;
  return 0;
}

```
