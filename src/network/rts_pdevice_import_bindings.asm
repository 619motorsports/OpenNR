.386
.model flat
EXTERN ?construct_1000cf60@RtsPDevice@network@nr2003@@QAEPAU123@XZ:PROC
EXTERN ?destroy_1000cfa0@RtsPDevice@network@nr2003@@QAEXXZ:PROC
EXTERN ?close_1000cfc0@RtsPDevice@network@nr2003@@QAEIXZ:PROC
EXTERN ?open_1000cfd0@RtsPDevice@network@nr2003@@QAEIPBD@Z:PROC
EXTERN ?control_1000d030@RtsPDevice@network@nr2003@@QAEIIPAXI0IPAI@Z:PROC
.data
ALIGN 4
PUBLIC __imp_??0PDevice@@QAE@XZ
__imp_??0PDevice@@QAE@XZ DD OFFSET ?construct_1000cf60@RtsPDevice@network@nr2003@@QAEPAU123@XZ
PUBLIC __imp_??1PDevice@@QAE@XZ
__imp_??1PDevice@@QAE@XZ DD OFFSET ?destroy_1000cfa0@RtsPDevice@network@nr2003@@QAEXXZ
PUBLIC __imp_?CloseHandle@PDevice@@QAE_NXZ
__imp_?CloseHandle@PDevice@@QAE_NXZ DD OFFSET ?close_1000cfc0@RtsPDevice@network@nr2003@@QAEIXZ
PUBLIC __imp_?CreateFileA@PDevice@@QAE_NPBD@Z
__imp_?CreateFileA@PDevice@@QAE_NPBD@Z DD OFFSET ?open_1000cfd0@RtsPDevice@network@nr2003@@QAEIPBD@Z
PUBLIC __imp_?DeviceIoControl@PDevice@@QAE_NKPAXK0KPAK@Z
__imp_?DeviceIoControl@PDevice@@QAE_NKPAXK0KPAK@Z DD OFFSET ?control_1000d030@RtsPDevice@network@nr2003@@QAEIIPAXI0IPAI@Z
END
