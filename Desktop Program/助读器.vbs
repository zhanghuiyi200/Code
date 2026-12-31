Option Explicit
Dim userInput, voice, speed, volume, loopNum, i, filePath, fso, ts
Dim mode, clip, saveAudio, stream, savePath
Set voice = CreateObject("SAPI.SpVoice")
Set fso = CreateObject("Scripting.FileSystemObject")

'===== 1. 基础参数配置 =====
'语速范围：-10 ~ 10，越大读得越快
speed = CInt(InputBox("请设置朗读语速(-10~10)：" & vbCrLf & "默认0正常速度", "语速设置", 0))
If speed < -10 Or speed > 10 Then speed = 0 '非法数值重置
voice.Rate = speed

'音量范围：0 ~ 100
volume = CInt(InputBox("请设置音量(0~100)：" & vbCrLf & "默认100最大音量", "音量设置", 100))
If volume < 0 Or volume > 100 Then volume = 100
voice.Volume = volume

'===== 2. 选择朗读模式 =====
mode = InputBox("请选择朗读模式：" & vbCrLf & _
"1 - 手动输入文字朗读" & vbCrLf & _
"2 - 读取TXT文本文件朗读" & vbCrLf & _
"3 - 读取剪贴板文字朗读", "模式选择", 1)

Select Case mode
Case "1"
    '手动输入文本
    userInput = InputBox("请输入需要朗读的文字：", "文字输入")
    If userInput = "" Then
        MsgBox "未输入任何文字，程序退出", 64
        WScript.Quit
    End If

Case "2"
    '读取本地txt文件
    filePath = InputBox("请粘贴TXT文件完整路径：", "文件读取", "D:\test.txt")
    If Not fso.FileExists(filePath) Then
        MsgBox "文件不存在，请检查路径！", 16
        WScript.Quit
    End If
    Set ts = fso.OpenTextFile(filePath, 1)
    userInput = ts.ReadAll
    ts.Close
    If Trim(userInput) = "" Then
        MsgBox "文本文件为空，程序退出", 64
        WScript.Quit
    End If

Case "3"
    '读取剪贴板内容
    Set clip = CreateObject("htmlfile")
    userInput = clip.parentWindow.clipboardData.getData("text")
    If userInput = "" Then
        MsgBox "剪贴板无文字内容，程序退出", 64
        WScript.Quit
    End If

Case Else
    MsgBox "输入模式错误，程序退出", 16
    WScript.Quit
End Select

'===== 3. 设置重复朗读次数 =====
loopNum = CInt(InputBox("设置重复朗读次数：" & vbCrLf & "输入0 = 只朗读1次", "重复设置", 0))
If loopNum < 0 Then loopNum = 0

'===== 4. 开始朗读 + 错误捕获 =====
On Error Resume Next
For i = 0 To loopNum
    voice.Speak userInput
    If Err.Number <> 0 Then
        MsgBox "朗读出错：" & Err.Description, 16
        Exit For
    End If
Next
On Error GoTo 0

'===== 5. 可选：导出朗读音频为wav文件 =====
saveAudio = MsgBox("朗读完成！是否将语音保存为WAV音频文件？", 4, "保存语音")
If saveAudio = 6 Then
    Set stream = CreateObject("SAPI.SpFileStream")
    savePath = InputBox("输入保存音频完整路径（以.wav结尾）", "保存音频", "D:\朗读音频.wav")
    If Right(savePath, 4) <> ".wav" Then savePath = savePath & ".wav"
    stream.Open savePath, 3
    voice.AudioOutputStream = stream
    voice.Speak userInput
    stream.Close
    MsgBox "音频保存成功！路径：" & savePath, 64
End If

MsgBox "助读程序执行完毕", 64
WScript.Quit