global breaking_chocolate
; uint32_t breaking_chocolate(uint32_t n, uint32_t m);

section .text

breaking_chocolate:
  mov eax, edi ; columns
  mov ebx, esi ; rows
  
  xor edx, edx ; result

  test eax, eax
  jz .rows_loop_end

  test ebx, ebx
  jz .rows_loop_end


  ; possible splits
  dec eax ; Xsplits=columns-1
  dec ebx ; Ysplits=rows-1
  
  
  .split_each_row: 
    xor ecx, ecx 
    .rows_loop:
      add edx, eax ; row splits
      cmp ecx, ebx
      jge .rows_loop_end
      inc edx; row cut (from first)
      inc ecx
      jmp .rows_loop
      .rows_loop_end:
        
        mov eax, edx
        ret

section .note.GNU-stack noalloc noexec nowrite progbits
