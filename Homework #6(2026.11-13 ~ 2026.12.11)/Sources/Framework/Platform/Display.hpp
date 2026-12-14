/**
 * @file
 * @brief Win32 창 핸들과 창의 표시 크기, 위치 및 스타일 관리 인터페이스를 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"

namespace TUK
{
	/**
	 * @class Display
	 * @brief Win32 창 핸들과 창의 표시 크기, 위치 및 스타일 관리 기능을 제공합니다.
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
		 * @brief 지정한 Win32 창 핸들을 소유하는 디스플레이 인스턴스를 초기화합니다.
		 * @param[in] windowHandle 해당 디스플레이가 관리할 Win32 창 핸들
		 */
		explicit Display(HWND windowHandle) noexcept;
		~Display() noexcept;

		Display(const Display&) = delete;
		Display& operator=(const Display&) = delete;

		Display(Display&&) noexcept = default;
		Display& operator=(Display&&) noexcept = default;

		/**
		 * @brief 해당 디스플레이가 관리하는 Win32 창 핸들을 반환합니다.
		 * @return 관리 중인 Win32 창 핸들
		 */
		[[nodiscard]] HWND GetHWND() const noexcept;

		/**
		 * @brief 해당 디스플레이에 부여된 고유 식별자를 반환합니다.
		 * @return 디스플레이 고유 식별자
		 */
		[[nodiscard]] ID GetID() const noexcept;

		/**
		 * @brief 창 제목 표시줄의 문자열을 반환합니다.
		 * @return 현재 창 제목 문자열
		 */
		[[nodiscard]] LPCTSTR GetCaption() const noexcept;

		/**
		 * @brief 지정한 문자열로 창 제목 표시줄을 설정합니다.
		 * @param[in] value 새로 설정할 창 제목 문자열
		 */
		void SetCaption(LPCTSTR value) noexcept;

		/**
		 * @brief 창의 현재 화면 좌표를 반환합니다.
		 * @return 화면 기준 창의 왼쪽 상단 좌표
		 */
		[[nodiscard]] Vector2D<I32> GetPosition() const noexcept;

		/**
		 * @brief 지정한 화면 좌표로 창의 위치를 이동합니다.
		 * @param[in] position 이동할 창의 왼쪽 상단 화면 좌표
		 */
		void SetPosition(const Vector2D<I32>& position) noexcept;

		/**
		 * @brief 테두리와 제목 표시줄을 포함한 창의 전체 크기를 반환합니다.
		 * @return 창의 전체 너비와 높이
		 */
		[[nodiscard]] Vector2D<I32> GetSize() const noexcept;

		/**
		 * @brief 테두리와 제목 표시줄을 포함한 창의 전체 크기를 설정합니다.
		 * @param[in] size 새로 적용할 창의 전체 너비와 높이
		 */
		void SetSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 실제 그리기가 이루어지는 클라이언트 영역의 크기를 반환합니다.
		 * @return 클라이언트 영역의 너비와 높이
		 */
		[[nodiscard]] Vector2D<I32> GetClientSize() const noexcept;

		/**
		 * @brief 지정한 크기에 맞춰 창의 클라이언트 영역 크기를 설정합니다.
		 * @param[in] size 새로 적용할 클라이언트 영역의 너비와 높이
		 */
		void SetClientSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 해당 창에 닫기 요청이 들어왔는지 확인합니다.
		 * @return 창의 닫기 요청 여부
		 */
		[[nodiscard]] bool ShouldClose() const noexcept;

		/**
		 * @brief 해당 창의 닫기 요청 상태를 설정합니다.
		 * @param[in] value 닫기를 요청하려면 참, 취소하려면 거짓
		 */
		void SetShouldClose(bool value) noexcept;

		/**
		 * @brief 해당 창의 Win32 스타일 플래그를 반환합니다.
		 * @return 현재 적용된 Win32 창 스타일 플래그
		 */
		[[nodiscard]] DWORD GetStyle() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 창의 Win32 스타일 플래그를 설정합니다.
		 * @param[in] value 새로 적용할 Win32 창 스타일 플래그
		 */
		void SetStyle(DWORD value) noexcept;

		/**
		 * @brief 해당 창의 Win32 확장 스타일 플래그를 반환합니다.
		 * @return 현재 적용된 Win32 창 확장 스타일 플래그
		 */
		[[nodiscard]] DWORD GetStyleEx() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 창의 Win32 확장 스타일 플래그를 설정합니다.
		 * @param[in] value 새로 적용할 Win32 창 확장 스타일 플래그
		 */
		void SetStyleEx(DWORD value) noexcept;

	private:
		/**
		 * @brief 새로 생성되는 디스플레이에 부여할 다음 고유 식별자 값.
		 */
		inline static ID nextId = static_cast<ID>(0);

		/**
		 * @brief 해당 디스플레이가 관리하는 Win32 창 핸들.
		 */
		HWND hWnd;

		/**
		 * @brief 해당 창에 닫기 요청이 접수되었는지 여부.
		 */
		bool shouldClose;

		/**
		 * @brief 등록된 디스플레이를 구분하는 고유 식별자.
		 */
		ID id;
	};
}
