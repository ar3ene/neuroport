// ----------------------------------------- //
//                Port32 v2.2                //
//    I/O Port Access Under Windows 95/98    //
//     Copyright 1998, 1999 Yariv Kaplan     //
//             WWW.INTERNALS.COM             //
// ----------------------------------------- //
#include <stdafx.h> //jing

//#include <windows.h>
#include "Port32.h"

// These are our ring 0 functions responsible for tinkering with the hardware ports.
// They have a similar privilege to a Windows VxD and are therefore free to access
// protected system resources (such as the page tables) and even place calls to
// exported VxD services.
//
//__declspec(naked) void Ring0GetPortByte()
//{
//  //_asm In AL, DX
//  //_asm Mov [EBX], AL
//  //_asm Retf
//}
//
//__declspec(naked) void Ring0SetPortByte()
//{
//  //_asm Mov AL, [EBX]
//  //_asm Out DX, AL
//  //_asm Retf
//}

// This function makes it possible to call ring 0 code from a ring 3
// application.

bool CallRing0(PVOID pvRing0FuncAddr, WORD wPortAddr, PBYTE pbPortVal)
{

  //GDT_DESCRIPTOR *pGDTDescriptor;
  //GDTR gdtr;

  //_asm Sgdt [gdtr]

  //// Skip the null descriptor

  //pGDTDescriptor = (GDT_DESCRIPTOR *)(gdtr.dwGDTBase + 8);

  //// Search for a free GDT descriptor

  //for (WORD wGDTIndex = 1; wGDTIndex < (gdtr.wGDTLimit / 8); wGDTIndex++)
  //{
  //  if (pGDTDescriptor->Type == 0     &&
  //      pGDTDescriptor->System == 0   &&
  //      pGDTDescriptor->DPL == 0      &&
  //      pGDTDescriptor->Present == 0)
  //  {
  //    // Found one !
  //    // Now we need to transform this descriptor into a callgate.
  //    // Note that we're using selector 0x28 since it corresponds
  //    // to a ring 0 segment which spans the entire linear address
  //    // space of the processor (0-4GB).

  //    CALLGATE_DESCRIPTOR *pCallgate;

  //    pCallgate =	(CALLGATE_DESCRIPTOR *) pGDTDescriptor;
  //    pCallgate->Offset_0_15 = LOWORD(pvRing0FuncAddr);
  //    pCallgate->Selector = 0x28;
  //    pCallgate->ParamCount =	0;
  //    pCallgate->Unused = 0;
  //    pCallgate->Type = 0xc;
  //    pCallgate->System = 0;
  //    pCallgate->DPL = 3;
  //    pCallgate->Present = 1;
  //    pCallgate->Offset_16_31 = HIWORD(pvRing0FuncAddr);

  //    // Prepare the far call parameters

  //    WORD CallgateAddr[3];

  //    CallgateAddr[0] = 0x0;
  //    CallgateAddr[1] = 0x0;
  //    CallgateAddr[2] = (wGDTIndex << 3) | 3;

  //    // Please fasten your seat belts!
  //    // We're about to make a hyperspace jump into RING 0.

  //    _asm Mov DX, [wPortAddr]
  //    _asm Mov EBX, [pbPortVal]
  //    _asm Call FWORD PTR [CallgateAddr]

  //    // We have made it !
  //    // Now free the GDT descriptor

  //    memset(pGDTDescriptor, 0, 8);

  //    // Our journey was successful. Seeya.

  //    return true;
  //  }

  //  // Advance to the next GDT descriptor

  //  pGDTDescriptor++; 
  //}

  // Whoops, the GDT is full

  return false;
}


short GetPortByte(WORD wPortAddr)
{
  BYTE bPortVal;
  bool Result;

  //Result = CallRing0((PVOID)Ring0GetPortByte, wPortAddr, &bPortVal);

  if (Result == false)
  {
    return -1;
  }
  else
  {
    return bPortVal;
  }
}


bool SetPortByte(WORD wPortAddr, BYTE bPortVal)
{
  return 0;//CallRing0((PVOID)Ring0SetPortByte, wPortAddr, &bPortVal);
}
