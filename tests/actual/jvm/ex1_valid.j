; Sinh tự động bởi trình biên dịch UPL (Req 3: TAC -> Jasmin / Java bytecode)
.class public ex1_valid
.super java/lang/Object

.method public <init>()V
    aload_0
    invokespecial java/lang/Object/<init>()V
    return
.end method

.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals 20

    ; --- khởi tạo giá trị mặc định cho các biến ---
    iconst_0
    istore 1    ; x_0 : int
    iconst_0
    istore 2    ; t0 : int
    iconst_0
    istore 3    ; t1 : int
    iconst_0
    istore 4    ; y_0 : int
    iconst_0
    istore 5    ; t2 : bool
    iconst_0
    istore 6    ; a_0 : bool
    iconst_0
    istore 7    ; i_1 : int
    iconst_0
    istore 8    ; t3 : bool
    iconst_0
    istore 9    ; t4 : int
    iconst_0
    istore 10    ; t5 : int
    iconst_0
    istore 11    ; t6 : int
    iconst_0
    istore 12    ; t7 : bool
    iconst_0
    istore 13    ; b1_10 : int
    iconst_0
    istore 14    ; t8 : int
    iconst_0
    istore 15    ; t9 : int
    iconst_0
    istore 16    ; t10 : int
    iconst_0
    istore 17    ; t11 : bool
    iconst_0
    istore 18    ; t12 : int
    iconst_0
    istore 19    ; t13 : int

    ; = 1 - x_0
    iconst_1
    istore 1
    ; * 2 3 t0
    iconst_2
    iconst_3
    imul
    istore 2
    ; + x_0 t0 t1
    iload 1
    iload 2
    iadd
    istore 3
    ; = t1 - y_0
    iload 3
    istore 4
    ; >= x_0 y_0 t2
    iload 1
    iload 4
    if_icmpge CMP0_T
    iconst_0
    goto CMP0_E
CMP0_T:
    iconst_1
CMP0_E:
    istore 5
    ; = t2 - a_0
    iload 5
    istore 6
    ; = 0 - i_1
    iconst_0
    istore 7
    ; label - - L0
L0:
    ; < i_1 10 t3
    iload 7
    bipush 10
    if_icmplt CMP1_T
    iconst_0
    goto CMP1_E
CMP1_T:
    iconst_1
CMP1_E:
    istore 8
    ; ifFalse t3 - L1
    iload 8
    ifeq L1
    ; ** i_1 2 t4
    iload 7
    i2d
    iconst_2
    i2d
    invokestatic java/lang/Math/pow(DD)D
    d2i
    istore 9
    ; + x_0 t4 t5
    iload 1
    iload 9
    iadd
    istore 10
    ; = t5 - x_0
    iload 10
    istore 1
    ; + i_1 1 t6
    iload 7
    iconst_1
    iadd
    istore 11
    ; = t6 - i_1
    iload 11
    istore 7
    ; goto - - L0
    goto L0
    ; label - - L1
L1:
    ; ifFalse a_0 - L2
    iload 6
    ifeq L2
    ; print x_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
    ; goto - - L3
    goto L3
    ; label - - L2
L2:
    ; print y_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 4
    invokevirtual java/io/PrintStream/println(I)V
    ; label - - L3
L3:
    ; == x_0 1 t7
    iload 1
    iconst_1
    if_icmpeq CMP2_T
    iconst_0
    goto CMP2_E
CMP2_T:
    iconst_1
CMP2_E:
    istore 12
    ; ifFalse t7 - L4
    iload 12
    ifeq L4
    ; ifFalse a_0 - L5
    iload 6
    ifeq L5
    ; = 0 - x_0
    iconst_0
    istore 1
    ; goto - - L6
    goto L6
    ; label - - L5
L5:
    ; = 5 - x_0
    iconst_5
    istore 1
    ; label - - L6
L6:
    ; label - - L4
L4:
    ; label - - L7
L7:
    ; = 1 - b1_10
    iconst_1
    istore 13
    ; + b1_10 10 t8
    iload 13
    bipush 10
    iadd
    istore 14
    ; * t8 b1_10 t9
    iload 14
    iload 13
    imul
    istore 15
    ; = t9 - b1_10
    iload 15
    istore 13
    ; << x_0 1 t10
    iload 1
    iconst_1
    ishl
    istore 16
    ; = t10 - x_0
    iload 16
    istore 1
    ; > x_0 100 t11
    iload 1
    bipush 100
    if_icmpgt CMP3_T
    iconst_0
    goto CMP3_E
CMP3_T:
    iconst_1
CMP3_E:
    istore 17
    ; if t11 - L7
    iload 17
    ifne L7
    ; + x_0 y_0 t12
    iload 1
    iload 4
    iadd
    istore 18
    ; * t12 2 t13
    iload 18
    iconst_2
    imul
    istore 19
    ; print t13 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 19
    invokevirtual java/io/PrintStream/println(I)V

    return
.end method
