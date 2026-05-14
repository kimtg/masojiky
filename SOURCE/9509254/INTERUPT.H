#define IDM_INSTALL     101
#define IDM_DEINSTALL	102
#define IDM_QUIT		103

#define	SPIC_EOI_PORT	0xA0
#define	SPIC_MASK_PORT	0xA1
#define MPIC_EOI_PORT	0x20
#define MPIC_MASK_PORT	0x21
#define	EOI				0x20

#define IRQ0	0x8
#define IRQ1	0x9
#define IRQ3	0x0b
#define IRQ4	0x0c
#define IRQ5    0x0d
#define IRQ6	0x0e
#define IRQ7	0x0f
#define IRQ8	0x70
#define IRQ9	0x71
#define IRQ10	0x72
#define IRQ11	0x73
#define IRQ12	0x74
#define IRQ13	0x75
#define IRQ14	0x76
#define IRQ15	0x77

#define IRQ0_MASK	0x01
#define IRQ1_MASK	0x02
#define IRQ3_MASK	0x08
#define IRQ4_MASK	0x10
#define IRQ5_MASK	0x20
#define IRQ6_MASK	0x40
#define IRQ7_MASK 	0x80
#define IRQ8_MASK	0x01
#define IRQ9_MASK	0x02
#define IRQ10_MASK	0x04
#define IRQ11_MASK	0x08
#define IRQ12_MASK	0x10
#define IRQ13_MASK	0x20
#define IRQ14_MASK	0x40
#define IRQ15_MASK	0x80


long	FAR PASCAL MainWndProc(HWND, WORD, WPARAM, LPARAM);
BOOL	InitApplication(HANDLE);
BOOL	InitInstance(HANDLE, int);

void InstallInterruptHandler(void);
void DeInstallInterruptHandler(void);
