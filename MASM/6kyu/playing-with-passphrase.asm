global play_pass
extern malloc

;section .note.GNU-stack noalloc noexec nowrite progbits

section .text

; <--- char *play_pass(const char *phr, int shf) --->
play_pass:
  mov r8, rdi
  xor rdx,rdx                                                                                                                                                                            
  mov rax, rsi                                                                                                                                                                           
  mov rcx, 26                                                                                                                                                                            
  div rcx  ; shift cycles by chars                                                                                                                                                                               
  mov r9, rdx ;(rdx:rax)/rcx=rax(reminder in rdx)
; find *phr len and store into .bss
get_str_len:
  xor rcx, rcx
str_len_loop:
  mov al, byte [rdi]
  test al, al
  jz end_len_loop
  inc rdi
  inc rcx
  jmp str_len_loop
end_len_loop:
  mov r10, rcx
; main procedure of transformation without reverse
  inc rcx ;+0 string terminator
  mov rdi, rcx
  mov rax, [rel malloc wrt ..got]
  push r8
  push r9
  push r10
  call rax  ; allocated memory (for function return) in rax
  pop r10
  pop r9
  pop r8
  mov r11, rax
  test rax,rax 
  jz exception ; malloc error if returns 0 
  mov rdi, rax ; destination
  mov rsi, r8 ; source
  mov rbx, r9 ; shift
  xor rcx, rcx
main_loop:
  movzx eax, byte[rsi]
  test al, al
  jz main_loop_end ;end of string
; 1) shift each letter by a given number but the transformed letter 
;    must be a letter (circular shift)
shift_chars:
 cmp al, 0x41
  jb process_numbers
  cmp al, 0x5A
  ja process_numbers
  add al, bl ; shift char (7e+2=80)
  cmp al, 0x5A; test out of range
  jbe end_shift ; in range
  sub al, 0x5A  ; how far of range
  add al, 0x40 ; add out of range from beginning
end_shift:
  ;downcase each letter in odd position, upcase each letter in even position (the first character is in position 0), 
  test rcx, 1 ; oddity is zero bit
  jz save ;
  add al, 0x20; A=0x41 a=0x61
  jmp save 
process_numbers:
  cmp al, 0x30
  jb save
  cmp al, 0x39
  ja save
  push rbx
  mov bl, 0x69
  sub bl, al ; 0x39-code+0x30 = 0x69-code
  mov al, bl 
  pop rbx
save:
  mov byte[rdi], al ; save transformed letter
  inc rsi
  inc rdi  
  inc rcx
  jmp main_loop 
main_loop_end:
  mov rsi, r11
  lea rdi, [r11+r10-1] ;temp result address + len - 0x0 (string end)        
reverse_string:
  cmp rsi, rdi
  ja the_end
  mov al,[rsi]
  mov bl,[rdi]
  mov [rsi],bl
  mov [rdi],al
  inc rsi
  dec rdi
  jmp reverse_string  

the_end:
  lea rdi, [r11+r10]
  mov byte [rdi], 0
  mov rax, r11
  ret
    
exception:
  mov rax, 60 ; return 1
  mov rdi, 1
  syscall
  
; -----> end of passwdphr <-----
