#pragma once

// ====================================================================
// FALSO FRAMEWORK XUI (XBOX USER INTERFACE) PARA WINDOWS
// ====================================================================
// Este archivo simula la API gráfica de Xbox 360 para que el código
// de 4J Studios compile en PC sin modificaciones masivas.

#include <windows.h>

// Handle genérico para todos los objetos de la interfaz
typedef void* HXUIOBJ;

// Estructuras comunes de XUI que el juego intentará usar
struct XUI_INIT_PARAMS {
    DWORD dwVersion;
};

// Macros comunes de retorno de XUI
#define XUI_SUCCESS S_OK
#define XUI_FAIL E_FAIL

// Funciones vacías para silenciar las llamadas de inicialización y dibujado
inline HRESULT XuiInit(XUI_INIT_PARAMS* pParams) { return S_OK; }
inline HRESULT XuiUninit() { return S_OK; }
inline HRESULT XuiTimersRun() { return S_OK; }

// Simulador de dibujado y escena
inline HRESULT XuiSceneCreate(const wchar_t* szBasePath, const wchar_t* szScenePath, void* pInitData, HXUIOBJ* phScene) {
    if (phScene) *phScene = nullptr;
    return S_OK;
}
inline HRESULT XuiSceneNavigateForward(HXUIOBJ hParent, BOOL bStayVisible, HXUIOBJ hChild, int userIndex) { return S_OK; }
inline void XuiDestroyObject(HXUIOBJ hObj) {}
inline void XuiElementSetShow(HXUIOBJ hObj, BOOL bShow) {}

// A medida que encontremos más funciones de XUI faltantes, las añadiremos aquí.#pragma once
