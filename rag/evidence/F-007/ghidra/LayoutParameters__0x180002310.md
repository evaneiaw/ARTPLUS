---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180002310
nome: FromFile
assinatura: "int FromFile(GridParameters * this, char * param_1)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180002310"
---

# LayoutParameters :: FromFile @ 0x180002310

## Xrefs de entrada

- 18000ced4  DATA  from <data>
- 180012168  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- 180002270  FUN_180002270
- 180002f20  FUN_180002f20
- 1800080e4  FUN_1800080e4
- 1800081c0  __security_check_cookie
- EXTERNAL:00000032  setErrorHandler
- EXTERNAL:00000043  Initialize
- EXTERNAL:00000044  Terminate
- EXTERNAL:0000004a  HandlerBase
- EXTERNAL:00000050  parse
- EXTERNAL:00000051  XercesDOMParser
- EXTERNAL:00000053  operator_new

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: int __cdecl LayoutParameters::GridParameters::FromFile(char * __ptr64) __ptr64 */

int __thiscall LayoutParameters::GridParameters::FromFile(GridParameters *this,char *param_1)

{
  XercesDOMParser *pXVar1;
  HandlerBase *pHVar2;
  HandlerBase *pHVar3;
  undefined1 auStack_b8 [32];
  undefined4 local_98;
  XercesDOMParser *local_90;
  ulonglong local_38;
  
                    /* 0x2310  4  ?FromFile@GridParameters@LayoutParameters@@QEAAHPEAD@Z */
  local_38 = DAT_180011040 ^ (ulonglong)auStack_b8;
  local_98 = 0;
  xercesc_3_2::XMLPlatformUtils::Initialize
            ((char *)fgXercescDefaultLocale_exref,(char *)0x0,(PanicHandler *)0x0,
             (MemoryManager *)0x0);
  pXVar1 = xercesc_3_2::XMemory::operator_new(0xd8);
  local_90 = pXVar1;
  if (pXVar1 == (XercesDOMParser *)0x0) {
    pXVar1 = (XercesDOMParser *)0x0;
  }
  else {
    xercesc_3_2::XercesDOMParser::XercesDOMParser
              (pXVar1,(XMLValidator *)0x0,*(MemoryManager **)fgMemoryManager_exref,
               (XMLGrammarPool *)0x0);
    *(undefined ***)pXVar1 = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(pXVar1 + 8) = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(pXVar1 + 0x10) = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(pXVar1 + 0x18) = xercesc_3_2::XercesDOMParser::vftable;
    *(undefined ***)(pXVar1 + 0x20) = xercesc_3_2::XercesDOMParser::vftable;
  }
  pHVar2 = (HandlerBase *)FUN_1800080e4(0x20);
  local_90 = (XercesDOMParser *)pHVar2;
  if (pHVar2 == (HandlerBase *)0x0) {
    pHVar2 = (HandlerBase *)0x0;
  }
  else {
    xercesc_3_2::HandlerBase::HandlerBase(pHVar2);
    *(undefined ***)pHVar2 = xercesc_3_2::HandlerBase::vftable;
    *(undefined ***)(pHVar2 + 8) = xercesc_3_2::HandlerBase::vftable;
    *(undefined ***)(pHVar2 + 0x10) = xercesc_3_2::HandlerBase::vftable;
    *(undefined ***)(pHVar2 + 0x18) = xercesc_3_2::HandlerBase::vftable;
  }
  pHVar3 = pHVar2 + 0x18;
  if (pHVar2 == (HandlerBase *)0x0) {
    pHVar3 = (HandlerBase *)0x0;
  }
  xercesc_3_2::XercesDOMParser::setErrorHandler(pXVar1,(ErrorHandler *)pHVar3);
  xercesc_3_2::AbstractDOMParser::parse((AbstractDOMParser *)pXVar1,param_1);
  FUN_180002f20((AbstractDOMParser *)pXVar1,this);
  if (pXVar1 != (XercesDOMParser *)0x0) {
    (*(code *)**(undefined8 **)pXVar1)(pXVar1,1);
  }
  if (pHVar3 != (HandlerBase *)0x0) {
    (*(code *)**(undefined8 **)pHVar3)(pHVar3,1);
  }
  xercesc_3_2::XMLPlatformUtils::Terminate();
  return 0;
}

```
