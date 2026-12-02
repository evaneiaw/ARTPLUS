---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x180047e40
nome: FUN_180047e40
assinatura: "undefined FUN_180047e40(Grid * param_1, GAObject * param_2, GAObject * param_3)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Horizontal"
---

# DocumentLayout :: FUN_180047e40 @ 0x180047e40

## Xrefs de entrada

- 18009d510  DATA  from <data>
- 1800474db  UNCONDITIONAL_CALL  from FUN_180047420 @ 180047420

## Callees

- 1800265a0  GetDeprecatedWebDirection
- 180026910  GetGridProperties
- 180034650  GetLayoutProperties
- 18003ee70  FUN_18003ee70
- 180047820  FUN_180047820
- 180048060  FUN_180048060
- 180048340  FUN_180048340
- EXTERNAL:00000058  FindPartWithSides
- EXTERNAL:0000008d  GetPage
- EXTERNAL:000000a7  GetProperties
- EXTERNAL:00000128  GetContent
- EXTERNAL:0000012f  GetType
- EXTERNAL:000001b0  ~GAName
- EXTERNAL:000001b2  GAName
- EXTERNAL:000001b3  GetDoc
- EXTERNAL:000001b5  Put
- EXTERNAL:000001b8  ~GADoc
- EXTERNAL:000001d9  ~GBuffer
- EXTERNAL:000001da  GName
- EXTERNAL:000001dc  GBuffer

## Strings referenciadas no corpo

- `Horizontal`
- `ContinuousPrintingDirection`
- `Vertical`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

void FUN_180047e40(Grid *param_1,GAObject *param_2,GAObject *param_3)

{
  Type TVar1;
  GridProperties *pGVar2;
  Content *pCVar3;
  Page *pPVar4;
  Part *pPVar5;
  GBuffer *pGVar6;
  GADoc *pGVar7;
  GAObject *pGVar8;
  GName *pGVar9;
  PropertiesWithNotification *pPVar10;
  int local_res20;
  int iStackX_24;
  GADoc local_38 [8];
  GName local_30 [8];
  int local_28 [4];
  char local_18;
  char local_10;
  
  pGVar8 = param_3;
  pGVar2 = DocumentLayout::Grid::GetGridProperties(param_1);
  FUN_180048060((ulonglong *)pGVar2,param_2);
  FUN_180047820(param_1,param_2);
  pCVar3 = ArtDoc::ContentObject::GetContent((ContentObject *)param_1);
  DocumentLayout::GetDeprecatedWebDirection((Grid *)&local_res20);
  TVar1 = ArtDoc::Content::GetType(pCVar3);
  if ((char)TVar1 == '\0') {
    pPVar4 = ArtDoc::PageContent::GetPage((PageContent *)pCVar3);
    pPVar5 = DocumentEdit::FindPartWithSides(pPVar4);
    if ((pPVar5 != (Part *)0x0) &&
       (DocumentLayout::GetLayoutProperties((Part *)local_28), local_10 != '\0')) {
      if (local_18 == '\0') {
        iStackX_24 = (uint)iStackX_24._1_3_ << 8;
      }
      else {
        local_res20 = local_28[0];
        iStackX_24 = CONCAT31(iStackX_24._1_3_,1);
      }
    }
  }
  if ((char)iStackX_24 != '\0') {
    if (local_res20 == 1) {
      pGVar6 = (GBuffer *)GBuffer::GBuffer((GBuffer *)local_28,"Vertical");
      pGVar7 = (GADoc *)GAObject::GetDoc(param_2);
      pGVar8 = (GAObject *)GAName::GAName((GAName *)&local_res20,pGVar7,pGVar6,0);
      pGVar9 = (GName *)GName::GName(local_30,"ContinuousPrintingDirection");
      GADict::Put((GADict *)param_2,pGVar9,pGVar8);
      GAName::~GAName((GAName *)&local_res20);
      GADoc::~GADoc(local_38);
    }
    else {
      pGVar6 = (GBuffer *)GBuffer::GBuffer((GBuffer *)local_28,"Horizontal");
      pGVar7 = (GADoc *)GAObject::GetDoc(param_2);
      pGVar8 = (GAObject *)GAName::GAName((GAName *)&local_res20,pGVar7,pGVar6,0);
      pGVar9 = (GName *)GName::GName(local_30,"ContinuousPrintingDirection");
      GADict::Put((GADict *)param_2,pGVar9,pGVar8);
      GAName::~GAName((GAName *)&local_res20);
      GADoc::~GADoc(local_38);
    }
    GBuffer::~GBuffer((GBuffer *)local_28);
  }
  pCVar3 = ArtDoc::ContentObject::GetContent((ContentObject *)param_1);
  pPVar10 = ArtDoc::Content::GetProperties(pCVar3);
  FUN_18003ee70((longlong *)pPVar10,(undefined8 *)kUserScaling_exref);
  FUN_180048340(param_3,(longlong)param_1,pGVar8,param_2);
  return;
}

```
