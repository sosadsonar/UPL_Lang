; Sinh tự động bởi trình biên dịch UPL (Req 3: TAC -> Jasmin / Java bytecode)
.class public ex7_types_valid
.super java/lang/Object

.method public <init>()V
    aload_0
    invokespecial java/lang/Object/<init>()V
    return
.end method

.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals 35

    ; --- khởi tạo giá trị mặc định cho các biến ---
    iconst_0
    istore 1    ; i_0 : int
    fconst_0
    fstore 2    ; f_0 : float
    dconst_0
    dstore 3    ; d_0 : double
    dconst_0
    dstore 5    ; big_0 : double
    dconst_0
    dstore 7    ; small_0 : double
    iconst_0
    istore 9    ; c_0 : char
    iconst_0
    istore 10    ; nl_0 : char
    iconst_0
    istore 11    ; q_0 : char
    ldc ""
    astore 12    ; s_0 : string
    ldc ""
    astore 13    ; t_0 : string
    ldc ""
    astore 14    ; empty_0 : string
    iconst_0
    istore 15    ; ok_0 : bool
    fconst_0
    fstore 16    ; t0 : float
    fconst_0
    fstore 17    ; t1 : float
    dconst_0
    dstore 18    ; t2 : double
    ldc ""
    astore 20    ; t3 : string
    iconst_0
    istore 21    ; t4 : bool
    iconst_0
    istore 22    ; t5 : bool
    iconst_0
    istore 23    ; t6 : bool
    dconst_0
    dstore 24    ; t7 : double
    dconst_0
    dstore 26    ; t8 : double
    dconst_0
    dstore 28    ; r_4 : double
    iconst_0
    istore 30    ; k_5 : int
    iconst_0
    istore 31    ; t9 : bool
    iconst_0
    istore 32    ; t10 : int
    iconst_0
    istore 33    ; t11 : int
    iconst_0
    istore 34    ; t12 : bool

    ; = 10 - i_0
    bipush 10
    istore 1
    ; = 3.14f - f_0
    ldc 3.14
    fstore 2
    ; = 2.718281828 - d_0
    ldc2_w 2.7182818279999998
    dstore 3
    ; = 1.5e10 - big_0
    ldc2_w 15000000000.0
    dstore 5
    ; = 25e-3 - small_0
    ldc2_w 0.025000000000000001
    dstore 7
    ; = 'a' - c_0
    bipush 97
    istore 9
    ; = '\n' - nl_0
    bipush 10
    istore 10
    ; = '\'' - q_0
    bipush 39
    istore 11
    ; = "xin chao" - s_0
    ldc "xin chao"
    astore 12
    ; = "dong \"trich dan\" va \\ gach cheo" - t_0
    ldc "dong \"trich dan\" va \\ gach cheo"
    astore 13
    ; = "" - empty_0
    ldc ""
    astore 14
    ; = 1 - ok_0
    iconst_1
    istore 15
    ; * f_0 2 t0
    fload 2
    iconst_2
    i2f
    fmul
    fstore 16
    ; + t0 i_0 t1
    fload 16
    iload 1
    i2f
    fadd
    fstore 17
    ; = t1 - d_0
    fload 17
    f2d
    dstore 3
    ; = i_0 - f_0
    iload 1
    i2f
    fstore 2
    ; ** d_0 2 t2
    dload 3
    iconst_2
    i2d
    invokestatic java/lang/Math/pow(DD)D
    dstore 18
    ; = t2 - d_0
    dload 18
    dstore 3
    ; = c_0 - i_0
    iload 9
    istore 1
    ; + s_0 t_0 t3
    new java/lang/StringBuilder
    dup
    invokespecial java/lang/StringBuilder/<init>()V
    aload 12
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    aload 13
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invokevirtual java/lang/StringBuilder/toString()Ljava/lang/String;
    astore 20
    ; = t3 - s_0
    aload 20
    astore 12
    ; == c_0 'a' t4
    iload 9
    bipush 97
    if_icmpeq CMP0_T
    iconst_0
    goto CMP0_E
CMP0_T:
    iconst_1
CMP0_E:
    istore 21
    ; ifFalse t4 - L0
    iload 21
    ifeq L0
    ; print s_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    aload 12
    invokevirtual java/io/PrintStream/println(Ljava/lang/String;)V
    ; goto - - L1
    goto L1
    ; label - - L0
L0:
    ; print t_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    aload 13
    invokevirtual java/io/PrintStream/println(Ljava/lang/String;)V
    ; label - - L1
L1:
    ; > f_0 1.0 t5
    fload 2
    f2d
    ldc2_w 1.0
    dcmpl
    ifgt CMP1_T
    iconst_0
    goto CMP1_E
CMP1_T:
    iconst_1
CMP1_E:
    istore 22
    ; && t5 ok_0 t6
    iload 22
    iload 15
    iand
    istore 23
    ; ifFalse t6 - L2
    iload 23
    ifeq L2
    ; - d_0 - t7
    dload 3
    dneg
    dstore 24
    ; / t7 2.5 t8
    dload 24
    ldc2_w 2.5
    ddiv
    dstore 26
    ; = t8 - r_4
    dload 26
    dstore 28
    ; print r_4 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    dload 28
    invokevirtual java/io/PrintStream/println(D)V
    ; label - - L2
L2:
    ; = 0 - k_5
    iconst_0
    istore 30
    ; label - - L3
L3:
    ; < k_5 3 t9
    iload 30
    iconst_3
    if_icmplt CMP2_T
    iconst_0
    goto CMP2_E
CMP2_T:
    iconst_1
CMP2_E:
    istore 31
    ; ifFalse t9 - L4
    iload 31
    ifeq L4
    ; print k_5 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 30
    invokevirtual java/io/PrintStream/println(I)V
    ; + k_5 1 t10
    iload 30
    iconst_1
    iadd
    istore 32
    ; = t10 - k_5
    iload 32
    istore 30
    ; goto - - L3
    goto L3
    ; label - - L4
L4:
    ; label - - L5
L5:
    ; << i_0 1 t11
    iload 1
    iconst_1
    ishl
    istore 33
    ; = t11 - i_0
    iload 33
    istore 1
    ; < i_0 100 t12
    iload 1
    bipush 100
    if_icmplt CMP3_T
    iconst_0
    goto CMP3_E
CMP3_T:
    iconst_1
CMP3_E:
    istore 34
    ; if t12 - L5
    iload 34
    ifne L5
    ; print f_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    fload 2
    invokevirtual java/io/PrintStream/println(F)V
    ; print 'x' - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    bipush 120
    invokevirtual java/io/PrintStream/println(C)V
    ; print "hello" - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    ldc "hello"
    invokevirtual java/io/PrintStream/println(Ljava/lang/String;)V

    return
.end method
