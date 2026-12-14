/**
 * @file
 * @brief Win32 창 핸들과 창의 위치·크기·스타일을 관리하는 `Display` 클래스를 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

namespace TUK
{
	/**
	 * @class Display
	 * @brief Win32 창 핸들과 창의 표시 크기, 위치 및 스타일을 관리합니다.
	 */
	class Display
	{
		friend LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	public:
		/**
		 * @enum ID
		 * @brief 디스플레이를 구분하는 정수 식별자를 정의합니다.
		 */
		enum class ID : U32
		{
		};

		/**
		 * @brief Win32 창 핸들로 디스플레이 인스턴스를 초기화합니다.
		 * @param[in] hWnd 연결할 Win32 창 핸들
		 */
		explicit Display(HWND hWnd) noexcept;
		~Display() noexcept;

		Display(const Display&) = delete;
		Display& operator=(const Display&) = delete;

		Display(Display&&) = default;
		Display& operator=(Display&&) = default;

		/**
		 * @brief 연결된 Win32 창 핸들을 반환합니다.
		 * @return Win32 창 핸들
		 */
		[[nodiscard]] HWND GetHWND() const noexcept;

		/**
		 * @brief 해당 디스플레이의 고유 식별자를 반환합니다.
		 * @return 디스플레이 고유 식별자
		 */
		[[nodiscard]] ID GetID() const noexcept;

		/**
		 * @brief 창 제목 문자열을 반환합니다.
		 * @return 창 제목 문자열 포인터
		 */
		[[nodiscard]] LPCTSTR GetCaption() const noexcept;

		/**
		 * @brief 창 제목 문자열을 설정합니다.
		 * @param[in] value 새로 설정할 창 제목 문자열
		 */
		void SetCaption(LPCTSTR value) noexcept;

		/**
		 * @brief 화면상 창 영역의 좌상단 위치를 반환합니다.
		 * @return 창 좌상단 위치 좌표
		 */
		[[nodiscard]] Vector2D<I32> GetPosition() const noexcept;

		/**
		 * @brief 창 영역의 좌상단 위치를 설정합니다.
		 * @param[in] position 설정할 화면 좌상단 위치 좌표
		 */
		void SetPosition(const Vector2D<I32>& position) noexcept;

		/**
		 * @brief 테두리를 포함한 창 전체 크기를 반환합니다.
		 * @return 창 전체 너비와 높이
		 */
		[[nodiscard]] Vector2D<I32> GetSize() const noexcept;

		/**
		 * @brief 테두리를 포함한 창 전체 크기를 설정합니다.
		 * @param[in] size 설정할 창 전체 너비와 높이
		 */
		void SetSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 클라이언트 영역 크기를 반환합니다.
		 * @return 클라이언트 영역 너비와 높이
		 */
		[[nodiscard]] Vector2D<I32> GetClientSize() const noexcept;

		/**
		 * @brief 클라이언트 영역 크기를 설정합니다.
		 * @param[in] size 설정할 클라이언트 영역 너비와 높이
		 */
		void SetClientSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 창 닫기가 요청되었는지 확인합니다.
		 * @return 해당 창의 닫기 요청 여부
		 */
		[[nodiscard]] bool ShouldClose() const noexcept;

		/**
		 * @brief 창 닫기 요청 여부를 설정합니다.
		 * @param[in] value 설정할 닫기 요청 여부
		 */
		void SetShouldClose(bool value) noexcept;

		/**
		 * @brief 기본 Win32 창 스타일 플래그를 반환합니다.
		 * @return Win32 창 스타일 플래그
		 */
		[[nodiscard]] DWORD GetStyle() const noexcept;

		/**
		 * @brief 기본 Win32 창 스타일 플래그를 설정합니다.
		 * @param[in] value 설정할 Win32 창 스타일 플래그
		 */
		void SetStyle(DWORD value) noexcept;

		/**
		 * @brief 확장 Win32 창 스타일 플래그를 반환합니다.
		 * @return 확장 Win32 창 스타일 플래그
		 */
		[[nodiscard]] DWORD GetStyleEx() const noexcept;

		/**
		 * @brief 확장 Win32 창 스타일 플래그를 설정합니다.
		 * @param[in] value 설정할 확장 Win32 창 스타일 플래그
		 */
		void SetStyleEx(DWORD value) noexcept;

	private:
		/**
		 * @brief 새로 생성되는 디스플레이에 순차 할당할 다음 식별자.
		 */
		inline static ID nextId = static_cast<ID>(0);

		/**
		 * @brief 연결된 Win32 창 핸들.
		 */
		HWND hWnd;

		/**
		 * @brief 닫기 요청 여부.
		 */
		bool shouldClose;

		/**
		 * @brief 디스플레이 고유 식별자.
		 */
		ID id;
	};
}
