# Memory Manager - Advanced C++

**Autore:** Simone Giordano  

## Descrizione  
Questo progetto implementa un sistema di gestione della memoria **general purpose** in C++.  
Include il supporto a diversi allocatori, macro in stile C/C++ e compatibilità con i contenitori standard STL.  

## Funzionalità  
1. **Macro per allocazione/deallocazione**  
   - `MM_NEW` / `MM_DELETE`  
   - `MM_NEW_A` / `MM_DELETE_A`  
   - `MM_MALLOC` / `MM_FREE`  

2. **Allocatori**  
   - **SmallObjectAllocator**: blocchi fissi da 64 byte  
   - **GeneralAllocator**: malloc/free standard  

3. **MemoryManager**  
   - Instrada le allocazioni all’allocator appropriato  
   - Tiene traccia di ogni allocazione in una tabella interna  
   - Rileva memory leak e mostra statistiche (blocchi e byte attivi)  

4. **Compatibilità STL**  
   - Allocatore personalizzato `MMAllocator<T>`, utilizzabile con contenitori STL  
     (esempio: `std::vector<int, MMAllocator<int>>`)  
 

## Come compilare  
- Aprire il progetto in **Visual Studio**  
- Compilare ed eseguire `main.cpp`  
- Verranno eseguiti vari test che dimostrano il funzionamento del sistema  

## Output atteso  
- Messaggi di allocazione/deallocazione  
- Log dei costruttori/distruttori degli oggetti  
- Statistiche finali sull’uso della memoria  
- Segnalazione di eventuali memory leak non liberati  



