#include <user/syscall.h>

#include <stdint.h>

/**
 * @brief Führt einen Systemaufruf (Syscall) mittels SVC aus.
 * 
 * @details 
 * Diese Funktion implementiert die Aufrufkonvention für Systemaufrufe im User-Space. 
 * Dabei werden die Parameter in spezifischen CPU-Registern übergeben:
 * 
 * - **r0**: Enthält die Systemrufnummer, die den aufzurufenden Kernel-Dienst identifiziert.
 * - **r1**: Enthält das erste Argument des Systemrufs (falls vorhanden).
 * - **r2**: Enthält das zweite Argument des Systemrufs (falls vorhanden).
 * - **r3**: Enthält das dritte Argument des Systemrufs (falls vorhanden).
 * 
 * Nach Ausführung des Systemrufs liefert das Register **r0** den Rückgabewert des Systemrufs zurück.
 * 
 * @param number Systemrufnummer, die den aufzurufenden Kernel-Dienst identifiziert.
 * @param arg1 Erstes Argument des Systemrufs (abhängig von der Funktion, kann 0 sein).
 * @param arg2 Zweites Argument des Systemrufs (abhängig von der Funktion, kann 0 sein).
 * @param arg3 Drittes Argument des Systemrufs (abhängig von der Funktion, kann 0 sein).
 * 
 * @return uint32_t Der Rückgabewert des Systemrufs, bereitgestellt durch den Kernel.
 *         Für Systemrufe ohne definierten Rückgabewert ist der Rückgabewert undefiniert.
 */

static inline uint32_t syscall(uint32_t number, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    asm volatile(
        "mov r0, %0\n"    
        "mov r1, %1\n"    
        "mov r2, %2\n"    
        "mov r3, %3\n"    
        "svc 0"           
        :                 
        : "r"(number), "r"(arg1), "r"(arg2), "r"(arg3)       
        : "r0", "r1", "r2", "r3", "memory" 
    );

    uint32_t result;
    asm volatile("mov %0, r0" : "=r"(result)); 
    return result;
}

/**
 * @brief Beendet den aktuellen Thread.
 * 
 * @details Diese Funktion führt einen Systemruf aus, der den aktuellen Thread sofort beendet.
 *          Nach dem Aufruf dieser Funktion kehrt der Code nicht mehr zurück.
 * 
 * @note Der Kernel übernimmt die Bereinigung und Ressourcenfreigabe des Threads.
 */
void syscall_exit [[noreturn]] (void) {
    syscall(0, 0, 0, 0);
    __builtin_unreachable();
}

/**
 * @brief Erstellt einen neuen Thread.
 * 
 * @param f Zeiger auf die Funktion, die im neuen Thread ausgeführt werden soll.
 * @param args Zeiger auf die Argumente, die an die Funktion übergeben werden.
 * @param arg_size Größe der Argumente in Bytes.
 * 
 * @details Diese Funktion führt einen Systemruf aus, der einen neuen Thread erstellt, der mit der
 *          angegebenen Funktion startet. Der neue Thread erhält die übergebenen Argumente.
 * 
 * @note Es wird keine Rückmeldung über den Erfolg oder die Thread-ID zurückgegeben.
 */
void syscall_create_thread(void (*f)(void *), void *args, uint32_t arg_size) {
    syscall(1, (uint32_t)f, (uint32_t)args, arg_size);
}

/**
 * @brief Liest ein Zeichen aus dem Eingabepuffer.
 * 
 * @return char Das gelesene Zeichen aus dem Eingabepuffer.
 * 
 * @details Diese Funktion führt einen Systemruf aus, der ein Zeichen aus dem Ringbuffer liest. 
 *          Falls keine Eingabe verfügbar ist, wartet die Funktion, bis ein
 *          Zeichen verfügbar ist.
 */
char syscall_getc(void) {
    return (char)syscall(2, 0, 0, 0);
}

/**
 * @brief Gibt ein Zeichen auf der Standardausgabe aus.
 * 
 * @param c Das auszugebende Zeichen.
 * 
 * @details Diese Funktion führt einen Systemruf aus, der ein Zeichen auf der Konsole ausgibt.
 */
void syscall_putc(char c) {
    syscall(3, (uint32_t)c, 0, 0); 
}

/**
 * @brief Blockiert den aktuellen Thread für eine bestimmte Anzahl von Zyklen.
 * 
 * @param cycles Die Anzahl der Zyklen, für die der aktuelle Thread schlafen soll.
 * 
 * @details Diese Funktion führt einen Systemruf aus, der den aktuellen Thread blockiert.
 *          Der Thread wird erst wieder ausführbar, wenn die angegebene Anzahl von Zyklen
 *          abgelaufen ist.
 */
void syscall_sleep(unsigned int cycles) {
    syscall(4, (uint32_t)cycles, 0, 0); 
}

/**
 * @brief Führt einen nicht definierten Systemruf aus.
 * 
 * @details Diese Funktion führt einen Systemruf mit einer nicht definierten Funktionalität aus.
 */
void syscall_undefined(void) {
    syscall(5, 0, 0, 0);
}
