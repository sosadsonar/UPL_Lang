; Sinh tự động bởi trình biên dịch UPL (Req 3: TAC -> Jasmin / Java bytecode)
.class public slot_demo
.super java/lang/Object

.method public <init>()V
    aload_0
    invokespecial java/lang/Object/<init>()V
    return
.end method

.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals 7

    ; --- khởi tạo giá trị mặc định cho các biến ---
    iconst_0
    istore 1    ; a_0 : int
    dconst_0
    dstore 2    ; d_0 : double
    iconst_0
    istore 4    ; c_0 : char
    iconst_0
    istore 5    ; f_0 : bool
    ldc ""
    astore 6    ; s_0 : string

    ; = 10 - a_0
    bipush 10
    istore 1
    ; = 2.5 - d_0
    ldc2_w 2.5
    dstore 2
    ; = 'A' - c_0
    bipush 65
    istore 4
    ; = 1 - f_0
    iconst_1
    istore 5
    ; = "hi" - s_0
    ldc "hi"
    astore 6
    ; print a_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
    ; print d_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    dload 2
    invokevirtual java/io/PrintStream/println(D)V
    ; print c_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 4
    invokevirtual java/io/PrintStream/println(C)V
    ; print f_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 5
    invokevirtual java/io/PrintStream/println(Z)V
    ; print s_0 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    aload 6
    invokevirtual java/io/PrintStream/println(Ljava/lang/String;)V

    return
.end method
