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
	 * @brief 윈도우 32비트 창 핸들과 창의 표시 크기, 위치 및 스타일을 관리합니다.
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
		 * @brief `Display` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param hWnd 윈도우 32비트 창 핸들
		 */
		explicit Display(HWND hWnd) noexcept;
		~Display() noexcept;

		Display(const Display&) = delete;
		Display& operator=(const Display&) = delete;

		Display(Display&&) = default;
		Display& operator=(Display&&) = default;

		/**
		 * @brief `HWND`를 반환합니다.
		 * @return `HWND`
		 */
		[[nodiscard]] HWND GetHWND() const noexcept;

		/**
		 * @brief 식별자를 반환합니다.
		 * @return 식별자
		 */
		[[nodiscard]] ID GetID() const noexcept;

		/**
		 * @brief `Caption`를 반환합니다.
		 * @return `Caption`
		 */
		[[nodiscard]] LPCTSTR GetCaption() const noexcept;

		/**
		 * @brief `Caption`를 지정합니다.
		 * @param value 새로 설정할 `Caption`
		 */
		void SetCaption(LPCTSTR value) noexcept;

		/**
		 * @brief 위치를 반환합니다.
		 * @return 위치
		 */
		[[nodiscard]] Vector2D<I32> GetPosition() const noexcept;

		/**
		 * @brief 위치를 지정합니다.
		 * @param[in] position 위치
		 */
		void SetPosition(const Vector2D<I32>& position) noexcept;

		/**
		 * @brief 크기를 반환합니다.
		 * @return 크기
		 */
		[[nodiscard]] Vector2D<I32> GetSize() const noexcept;

		/**
		 * @brief 크기를 지정합니다.
		 * @param[in] size 크기
		 */
		void SetSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 클라이언트 영역 크기를 반환합니다.
		 * @return 클라이언트 영역 크기
		 */
		[[nodiscard]] Vector2D<I32> GetClientSize() const noexcept;

		/**
		 * @brief 클라이언트 영역 크기를 지정합니다.
		 * @param[in] size 크기
		 */
		void SetClientSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 닫기 실행 조건을 충족하는지 확인합니다.
		 * @return 해당 창의 종료 요청 여부
		 */
		[[nodiscard]] bool ShouldClose() const noexcept;

		/**
		 * @brief 닫기 요청 여부를 지정합니다.
		 * @param value 새로 설정할 닫기 요청 여부
		 */
		void SetShouldClose(bool value) noexcept;

		/**
		 * @brief 스타일을 반환합니다.
		 * @return 스타일
		 */
		[[nodiscard]] DWORD GetStyle() const noexcept;

		/**
		 * @brief 스타일을 지정합니다.
		 * @param value 새로 설정할 스타일
		 */
		void SetStyle(DWORD value) noexcept;

		/**
		 * @brief 확장 스타일을 반환합니다.
		 * @return 확장 스타일
		 */
		[[nodiscard]] DWORD GetStyleEx() const noexcept;

		/**
		 * @brief 확장 스타일을 지정합니다.
		 * @param value 새로 설정할 확장 스타일
		 */
		void SetStyleEx(DWORD value) noexcept;

	private:
		/**
		 * @brief 다음 식별자.
		 */
		inline static ID nextId = static_cast<ID>(0);

		/**
		 * @brief 윈도우 32비트 창 핸들.
		 */
		HWND hWnd;

		/**
		 * @brief 닫기 여부.
		 */
		bool shouldClose;

		/**
		 * @brief 식별자.
		 */
		ID id;
	};
}
