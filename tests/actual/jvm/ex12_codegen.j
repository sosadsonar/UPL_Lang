; Sinh tự động bởi trình biên dịch UPL (Req 3: TAC -> Jasmin / Java bytecode)
.class public ex12_codegen
.super java/lang/Object

.method public <init>()V
    aload_0
    invokespecial java/lang/Object/<init>()V
    return
.end method

.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals 47

    ; --- khởi tạo giá trị mặc định cho các biến ---
    iconst_0
    istore 1    ; x_0 : int
    iconst_0
    istore 2    ; x_1 : int
    iconst_0
    istore 3    ; t0 : int
    iconst_0
    istore 4    ; t1 : int
    iconst_0
    istore 5    ; t2 : int
    iconst_0
    istore 6    ; t3 : int
    iconst_0
    istore 7    ; t4 : int
    iconst_0
    istore 8    ; t5 : int
    iconst_0
    istore 9    ; t6 : int
    iconst_0
    istore 10    ; t_0 : bool
    iconst_0
    istore 11    ; t7 : bool
    iconst_0
    istore 12    ; f_0 : bool
    iconst_0
    istore 13    ; t8 : bool
    iconst_0
    istore 14    ; t9 : bool
    iconst_0
    istore 15    ; t10 : bool
    iconst_0
    istore 16    ; t11 : bool
    iconst_0
    istore 17    ; t12 : bool
    iconst_0
    istore 18    ; t13 : bool
    iconst_0
    istore 19    ; t14 : int
    iconst_0
    istore 20    ; t15 : int
    dconst_0
    dstore 21    ; t16 : double
    dconst_0
    dstore 23    ; d_0 : double
    fconst_0
    fstore 25    ; g_0 : float
    dconst_0
    dstore 26    ; t17 : double
    iconst_0
    istore 28    ; c_0 : char
    iconst_0
    istore 29    ; t18 : int
    ldc ""
    astore 30    ; s_0 : string
    ldc ""
    astore 31    ; t19 : string
    ldc ""
    astore 32    ; t20 : string
    iconst_0
    istore 33    ; t21 : bool
    iconst_0
    istore 34    ; t22 : bool
    iconst_0
    istore 35    ; u_0 : int
    iconst_0
    istore 36    ; sum_0 : int
    iconst_0
    istore 37    ; i_2 : int
    iconst_0
    istore 38    ; t23 : bool
    iconst_0
    istore 39    ; t24 : int
    iconst_0
    istore 40    ; t25 : bool
    iconst_0
    istore 41    ; t26 : int
    iconst_0
    istore 42    ; t27 : int
    iconst_0
    istore 43    ; t28 : int
    iconst_0
    istore 44    ; n_0 : int
    iconst_0
    istore 45    ; t29 : int
    iconst_0
    istore 46    ; t30 : bool

    ; = 7 - x_0
    bipush 7
    istore 1
    ; = 100 - x_1
    bipush 100
    istore 2
    ; print x_1 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 2
    invokevirtual java/io/PrintStream/println(I)V
    ; print x_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
    ; % x_0 4 t0
    iload 1
    iconst_4
    irem
    istore 3
    ; print t0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 3
    invokevirtual java/io/PrintStream/println(I)V
    ; & x_0 3 t1
    iload 1
    iconst_3
    iand
    istore 4
    ; print t1 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 4
    invokevirtual java/io/PrintStream/println(I)V
    ; | x_0 8 t2
    iload 1
    bipush 8
    ior
    istore 5
    ; print t2 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 5
    invokevirtual java/io/PrintStream/println(I)V
    ; ^ x_0 5 t3
    iload 1
    iconst_5
    ixor
    istore 6
    ; print t3 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 6
    invokevirtual java/io/PrintStream/println(I)V
    ; << x_0 3 t4
    iload 1
    iconst_3
    ishl
    istore 7
    ; = t4 - x_0
    iload 7
    istore 1
    ; print x_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
    ; >> x_0 2 t5
    iload 1
    iconst_2
    ishr
    istore 8
    ; = t5 - x_0
    iload 8
    istore 1
    ; print x_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
    ; - x_0 - t6
    iload 1
    ineg
    istore 9
    ; print t6 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 9
    invokevirtual java/io/PrintStream/println(I)V
    ; = 1 - t_0
    iconst_1
    istore 10
    ; ! t_0 - t7
    iload 10
    iconst_1
    ixor
    istore 11
    ; = t7 - f_0
    iload 11
    istore 12
    ; && t_0 f_0 t8
    iload 10
    iload 12
    iand
    istore 13
    ; print t8 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 13
    invokevirtual java/io/PrintStream/println(Z)V
    ; || t_0 f_0 t9
    iload 10
    iload 12
    ior
    istore 14
    ; print t9 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 14
    invokevirtual java/io/PrintStream/println(Z)V
    ; ! f_0 - t10
    iload 12
    iconst_1
    ixor
    istore 15
    ; print t10 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 15
    invokevirtual java/io/PrintStream/println(Z)V
    ; >= x_0 14 t11
    iload 1
    bipush 14
    if_icmpge CMP0_T
    iconst_0
    goto CMP0_E
CMP0_T:
    iconst_1
CMP0_E:
    istore 16
    ; != x_0 3 t12
    iload 1
    iconst_3
    if_icmpne CMP1_T
    iconst_0
    goto CMP1_E
CMP1_T:
    iconst_1
CMP1_E:
    istore 17
    ; && t11 t12 t13
    iload 16
    iload 17
    iand
    istore 18
    ; print t13 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 18
    invokevirtual java/io/PrintStream/println(Z)V
    ; ** 2 10 t14
    iconst_2
    i2d
    bipush 10
    i2d
    invokestatic java/lang/Math/pow(DD)D
    d2i
    istore 19
    ; print t14 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 19
    invokevirtual java/io/PrintStream/println(I)V
    ; / 7 2 t15
    bipush 7
    iconst_2
    idiv
    istore 20
    ; print t15 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 20
    invokevirtual java/io/PrintStream/println(I)V
    ; / 7 2.0 t16
    bipush 7
    i2d
    ldc2_w 2.0
    ddiv
    dstore 21
    ; print t16 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    dload 21
    invokevirtual java/io/PrintStream/println(D)V
    ; = 1.5e2 - d_0
    ldc2_w 150.0
    dstore 23
    ; = 0.5f - g_0
    ldc 0.5
    fstore 25
    ; + d_0 g_0 t17
    dload 23
    fload 25
    f2d
    dadd
    dstore 26
    ; print t17 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    dload 26
    invokevirtual java/io/PrintStream/println(D)V
    ; = 'A' - c_0
    bipush 65
    istore 28
    ; print c_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 28
    invokevirtual java/io/PrintStream/println(C)V
    ; + c_0 1 t18
    iload 28
    iconst_1
    iadd
    istore 29
    ; print t18 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 29
    invokevirtual java/io/PrintStream/println(I)V
    ; = "ab" - s_0
    ldc "ab"
    astore 30
    ; + s_0 "cd" t19
    new java/lang/StringBuilder
    dup
    invokespecial java/lang/StringBuilder/<init>()V
    aload 30
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    ldc "cd"
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invokevirtual java/lang/StringBuilder/toString()Ljava/lang/String;
    astore 31
    ; + t19 "A" t20
    new java/lang/StringBuilder
    dup
    invokespecial java/lang/StringBuilder/<init>()V
    aload 31
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    ldc "A"
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invokevirtual java/lang/StringBuilder/toString()Ljava/lang/String;
    astore 32
    ; = t20 - s_0
    aload 32
    astore 30
    ; print s_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    aload 30
    invokevirtual java/io/PrintStream/println(Ljava/lang/String;)V
    ; == s_0 "abcdA" t21
    aload 30
    ldc "abcdA"
    invokevirtual java/lang/String/equals(Ljava/lang/Object;)Z
    istore 33
    ; print t21 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 33
    invokevirtual java/io/PrintStream/println(Z)V
    ; != "a" "a" t22
    ldc "a"
    ldc "a"
    invokevirtual java/lang/String/equals(Ljava/lang/Object;)Z
    iconst_1
    ixor
    istore 34
    ; print t22 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 34
    invokevirtual java/io/PrintStream/println(Z)V
    ; print u_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 35
    invokevirtual java/io/PrintStream/println(I)V
    ; = 0 - sum_0
    iconst_0
    istore 36
    ; = 1 - i_2
    iconst_1
    istore 37
    ; label - - L0
L0:
    ; <= i_2 5 t23
    iload 37
    iconst_5
    if_icmple CMP2_T
    iconst_0
    goto CMP2_E
CMP2_T:
    iconst_1
CMP2_E:
    istore 38
    ; ifFalse t23 - L1
    iload 38
    ifeq L1
    ; % i_2 2 t24
    iload 37
    iconst_2
    irem
    istore 39
    ; == t24 0 t25
    iload 39
    iconst_0
    if_icmpeq CMP3_T
    iconst_0
    goto CMP3_E
CMP3_T:
    iconst_1
CMP3_E:
    istore 40
    ; ifFalse t25 - L2
    iload 40
    ifeq L2
    ; + sum_0 i_2 t26
    iload 36
    iload 37
    iadd
    istore 41
    ; = t26 - sum_0
    iload 41
    istore 36
    ; goto - - L3
    goto L3
    ; label - - L2
L2:
    ; - sum_0 i_2 t27
    iload 36
    iload 37
    isub
    istore 42
    ; = t27 - sum_0
    iload 42
    istore 36
    ; label - - L3
L3:
    ; + i_2 1 t28
    iload 37
    iconst_1
    iadd
    istore 43
    ; = t28 - i_2
    iload 43
    istore 37
    ; goto - - L0
    goto L0
    ; label - - L1
L1:
    ; print sum_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 36
    invokevirtual java/io/PrintStream/println(I)V
    ; = 3 - n_0
    iconst_3
    istore 44
    ; label - - L4
L4:
    ; - n_0 1 t29
    iload 44
    iconst_1
    isub
    istore 45
    ; = t29 - n_0
    iload 45
    istore 44
    ; print n_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 44
    invokevirtual java/io/PrintStream/println(I)V
    ; > n_0 0 t30
    iload 44
    iconst_0
    if_icmpgt CMP4_T
    iconst_0
    goto CMP4_E
CMP4_T:
    iconst_1
CMP4_E:
    istore 46
    ; if t30 - L4
    iload 46
    ifne L4

    return
.end method
