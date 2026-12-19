#include "stm32f4xx.h"
#include "faults.h"

#include "../LOG/log.h"
#include "../LOG/log_raw.h"


void Faults_Process(void *stackframe);


typedef struct __attribute__((packed)){
	uint32_t R0;
	uint32_t R1;
	uint32_t R2;
	uint32_t R3;
	uint32_t R12;
	uint32_t LR;      // Link Register
	uint32_t PC;      // Program Counter
	uint32_t xPSR;    // Status Register
}StackFrame_t;


typedef union __attribute__((packed)){
	uint32_t word;
	struct{
		/* MMFSR */
		uint32_t IACCVIOL:1;    // Instruction Access Violation
		uint32_t DACCVIOL:1;    // Data Access Violation
		uint32_t RESERVED1:1;   // Reserved
		uint32_t MUNSTKERR:1;   // Unstacking Error on Exception Return
		uint32_t MSTKERR:1;     // Stacking Error on Exception Entry
		uint32_t MLSPERR:1;     // FP Lazy State Preservation
		uint32_t RESERVED2:1;   // Reserved
		uint32_t MMARVALID:1;   // MMFAR Valid
		/* BFSR */
		uint32_t IBUSERR:1;     // Instruction Bus Error
		uint32_t PRECISERR:1;   // Precise Data Bus Error
		uint32_t IMPRECISERR:1; // Imprecise Data Bus Error
		uint32_t UNSTKERR:1;    // Unstacking Error on Exception Return
		uint32_t STKERR:1;      // Stacking Error on Exception Entry
		uint32_t LSPERR:1;      // FP Lazy State Preservation
		uint32_t RESERVED3:1;   // Reserved
		uint32_t BFARVALID:1;   // BFAR Valid
		/* UFSR */
		uint32_t UNDEFINSTR:1;  // Undefined Instruction
		uint32_t INVSTATE:1;    // Invalid State
		uint32_t INVPC:1;       // Invalid PC Load
		uint32_t NOCP:1;        // No Coprocessor
		uint32_t RESERVED4:4;   // Reserved Bits
		uint32_t UNALIGNED:1;   // Unaligned Access
		uint32_t DIVBYZERO:1;   // Divide by Zero
		uint32_t RESERVED5:6;   // Reserved Bits
	};
}CFSR_t;


__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile
    (
        " tst lr, #4        \n"  // Test bit 2 of EXC_RETURN (LR) to determine active stack (0 = MSP, 1 = PSP)
        " ite eq            \n"  // Prepare conditional execution (If-Then-Else) based on the zero flag
        " mrseq r0, msp     \n"  // If bit 2 is 0, load Main Stack Pointer (MSP) into R0 (1st argument)
        " mrsne r0, psp     \n"  // If bit 2 is 1, load Process Stack Pointer (PSP) into R0 (1st argument)
        " b Faults_Process  \n"  // Branch to fault_analyzer
    );
}


static void printReg(const char *label, uint32_t val)
{
	Log_RawPuts(label);
	Log_RawPutHex32(val);
	Log_RawPuts("\n");
}


static void printStackFrame(const StackFrame_t *StackFrame)
{
	printReg("R0  : ", StackFrame->R0);
	printReg("R1  : ", StackFrame->R1);
	printReg("R2  : ", StackFrame->R2);
	printReg("R3  : ", StackFrame->R3);
	printReg("R12 : ", StackFrame->R12);
	printReg("LR  : ", StackFrame->LR);
	printReg("PC  : ", StackFrame->PC);
	printReg("xPSR: ", StackFrame->xPSR);
}


static void printMMFSR(const CFSR_t* CFSR)
{
	if (CFSR->IACCVIOL)  	Log_RawPuts("MemManageFault: IACCVIOL\n");
	if (CFSR->DACCVIOL)		Log_RawPuts("MemManageFault: DACCVIOL\n");
	if (CFSR->MUNSTKERR)	Log_RawPuts("MemManageFault: MUNSTKERR\n");
	if (CFSR->MSTKERR)		Log_RawPuts("MemManageFault: MSTKERR\n");
	if (CFSR->MLSPERR)		Log_RawPuts("MemManageFault: MLSPERR\n");
	if (CFSR->MMARVALID)	printReg("MMFAR: ", SCB->MMFAR);
}


static void printBFSR(const CFSR_t* CFSR)
{
	if (CFSR->IBUSERR)      Log_RawPuts("BusFault: IBUSERR\n");
	if (CFSR->PRECISERR)	Log_RawPuts("BusFault: PRECISERR\n");
	if (CFSR->IMPRECISERR)	Log_RawPuts("BusFault: IMPRECISERR\n");
	if (CFSR->UNSTKERR)		Log_RawPuts("BusFault: UNSTKERR\n");
	if (CFSR->STKERR)  		Log_RawPuts("BusFault: STKERR\n");
	if (CFSR->LSPERR)  		Log_RawPuts("BusFault: LSPERR\n");
	if (CFSR->BFARVALID)	printReg("BFAR : ", SCB->BFAR);
}


static void printUFSR(const CFSR_t* CFSR)
{
	if (CFSR->UNDEFINSTR)   Log_RawPuts("UsageFault: UNDEFINSTR\n");
	if (CFSR->INVSTATE)     Log_RawPuts("UsageFault: INVSTATE\n");
	if (CFSR->INVPC)        Log_RawPuts("UsageFault: INVPC\n");
	if (CFSR->NOCP)    		Log_RawPuts("UsageFault: NOCP\n");
	if (CFSR->UNALIGNED)    Log_RawPuts("UsageFault: UNALIGNED\n");
	if (CFSR->DIVBYZERO)	Log_RawPuts("UsageFault: DIVBYZERO\n");
}


void Faults_Init(void)
{
	// Enable DIVBYZERO
	SCB->CCR |= SCB_CCR_DIV_0_TRP_Msk;
}


__attribute__((used)) void Faults_Process(void *stackframe)
{
	uint32_t hfsr;
	CFSR_t   CFSR;

	Log_Flush();

	hfsr      = SCB->HFSR;
	CFSR.word = SCB->CFSR;

    if (hfsr & SCB_HFSR_FORCED_Msk) {
        Log_RawPuts("HardFault: FORCED\n");

        if (CFSR.word & SCB_CFSR_MEMFAULTSR_Msk) printMMFSR(&CFSR);
        if (CFSR.word & SCB_CFSR_BUSFAULTSR_Msk) printBFSR(&CFSR);
        if (CFSR.word & SCB_CFSR_USGFAULTSR_Msk) printUFSR(&CFSR);

        if (CFSR.word == 0)
            Log_RawPuts("Undefined Error\n");
    }

    if (hfsr & SCB_HFSR_VECTTBL_Msk) {
		Log_RawPuts("HardFault: VECTTBL\n");
	}

    if (hfsr & SCB_HFSR_DEBUGEVT_Msk) {
        Log_RawPuts("HardFault: DEBUGEVT\n");
	}

	if (stackframe)
    	printStackFrame((const StackFrame_t*)stackframe);

    while (1);
}
