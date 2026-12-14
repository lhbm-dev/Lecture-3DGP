/**
 * @file
 * @brief Win32 창 핸들과 크기·위치·스타일 제어 인터페이스를 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/Common.hpp"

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
		 * @brief 지정한 Win32 창 핸들을 감싸는 디스플레이를 생성하고 고유 식별자를 부여합니다.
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
		 * @return 연결된 Win32 창 핸들
		 */
		[[nodiscard]] HWND GetHWND() const noexcept;

		/**
		 * @brief 해당 디스플레이에 부여된 고유 식별자를 반환합니다.
		 * @return 디스플레이 고유 식별자
		 */
		[[nodiscard]] ID GetID() const noexcept;

		/**
		 * @brief 창의 제목 표시줄 문자열을 반환합니다.
		 * @return 창 제목 문자열 포인터
		 */
		[[nodiscard]] LPCTSTR GetCaption() const noexcept;

		/**
		 * @brief 창의 제목 표시줄 문자열을 설정합니다.
		 * @param[in] value 새로 설정할 창 제목 문자열
		 */
		void SetCaption(LPCTSTR value) noexcept;

		/**
		 * @brief 화면 좌표 기준의 창 왼쪽 위 모서리 위치를 반환합니다.
		 * @return 창의 화면 좌표 위치(픽셀)
		 */
		[[nodiscard]] Vector2D<I32> GetPosition() const noexcept;

		/**
		 * @brief 화면 좌표 기준의 창 왼쪽 위 모서리 위치를 설정합니다.
		 * @param[in] position 새로 이동할 창의 화면 좌표 위치(픽셀)
		 */
		void SetPosition(const Vector2D<I32>& position) noexcept;

		/**
		 * @brief 테두리와 제목 표시줄을 포함한 창 전체 크기를 반환합니다.
		 * @return 창 전체 너비와 높이(픽셀)
		 */
		[[nodiscard]] Vector2D<I32> GetSize() const noexcept;

		/**
		 * @brief 테두리와 제목 표시줄을 포함한 창 전체 크기를 설정합니다.
		 * @param[in] size 새로 설정할 창 전체 너비와 높이(픽셀)
		 */
		void SetSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 테두리를 제외한 창 내부 클라이언트 영역 크기를 반환합니다.
		 * @return 클라이언트 영역 너비와 높이(픽셀)
		 */
		[[nodiscard]] Vector2D<I32> GetClientSize() const noexcept;

		/**
		 * @brief 테두리를 제외한 창 내부 클라이언트 영역 크기를 설정합니다.
		 * @param[in] size 새로 설정할 클라이언트 영역 너비와 높이(픽셀)
		 */
		void SetClientSize(const Vector2D<I32>& size) noexcept;

		/**
		 * @brief 해당 창에 닫기 요청이 전달되었는지 확인합니다.
		 * @return 해당 창의 종료 요청 여부
		 */
		[[nodiscard]] bool ShouldClose() const noexcept;

		/**
		 * @brief 해당 창의 닫기 요청 여부를 설정합니다.
		 * @param[in] value 새로 설정할 닫기 요청 여부
		 */
		void SetShouldClose(bool value) noexcept;

		/**
		 * @brief 해당 창의 Win32 기본 창 스타일 플래그를 반환합니다.
		 * @return Win32 창 스타일 비트 마스크
		 */
		[[nodiscard]] DWORD GetStyle() const noexcept;

		/**
		 * @brief 해당 창의 Win32 기본 창 스타일 플래그를 설정합니다.
		 * @param[in] value 새로 적용할 Win32 창 스타일 비트 마스크
		 */
		void SetStyle(DWORD value) noexcept;

		/**
		 * @brief 해당 창의 Win32 확장 창 스타일 플래그를 반환합니다.
		 * @return Win32 확장 창 스타일 비트 마스크
		 */
		[[nodiscard]] DWORD GetStyleEx() const noexcept;

		/**
		 * @brief 해당 창의 Win32 확장 창 스타일 플래그를 설정합니다.
		 * @param[in] value 새로 적용할 Win32 확장 창 스타일 비트 마스크
		 */
		void SetStyleEx(DWORD value) noexcept;

	private:
		/**
		 * @brief 새 디스플레이 생성 시 발급할 다음 고유 식별자 값.
		 */
		inline static ID nextId = static_cast<ID>(0);

		/**
		 * @brief 해당 디스플레이와 연결된 Win32 창 핸들.
		 */
		HWND hWnd;

		/**
		 * @brief 창 닫기 요청 수신 여부.
		 */
		bool shouldClose;

		/**
		 * @brief 해당 디스플레이를 구분하는 고유 식별자.
		 */
		ID id;
	};
}
