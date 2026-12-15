/**
 * @file
 * @brief Win32 창 생성, 메시지 루프 처리 및 창 속성 관리를 담당하는 정적 창 클래스를 선언합니다.
 */

#pragma once

namespace TUK
{
	/**
	 * @class Window
	 * @brief Win32 창 생성과 메시지 루프를 관리합니다.
	 */
	class Window final
	{
		STATIC_CLASS(Window)
	public:
		/**
		 * @struct Options
		 * @brief 초기화 시 사용할 구성을 정의합니다.
		 */
		struct Options final
		{
			/**
			 * @brief 애플리케이션 인스턴스 핸들.
			 */
			HINSTANCE hInstance;

			/**
			 * @brief 등록할 창 클래스 이름.
			 */
			LPCWSTR className;

			/**
			 * @brief 창 제목 표시줄에 출력할 문자열.
			 */
			LPCWSTR title;

			/**
			 * @brief 창 생성 위치 X 좌표.
			 */
			float x;

			/**
			 * @brief 창 생성 위치 Y 좌표.
			 */
			float y;

			/**
			 * @brief 너비.
			 */
			float width;

			/**
			 * @brief 높이.
			 */
			float height;

			/**
			 * @brief 메인 창을 전체 화면으로 표시할지 여부.
			 */
			bool isFullscreen;

			/**
			 * @brief 메인 창의 크기를 사용자가 바꿀 수 있는지 여부.
			 */
			bool isResizable;

			/**
			 * @brief 메인 창의 테두리를 생략할지 여부.
			 */
			bool isBorderless;

			/**
			 * @brief 화면 표시를 모니터 새로 고침에 맞출지 여부.
			 */
			bool isVSync;
		};

		/**
		 * @brief 메인 창의 핸들을 반환합니다.
		 * @return 운영체제에서 메인 창을 식별하는 핸들
		 */
		[[nodiscard]] static HWND GetHWND();

		/**
		 * @brief 메인 창에 닫기 요청이 들어왔는지 확인합니다.
		 * @return 메인 창의 종료 요청 여부
		 */
		[[nodiscard]] static bool ShouldClose();

		/**
		 * @brief 지정한 값에 따라 메인 창의 닫기 요청 여부를 설정합니다.
		 * @param newShouldClose 메인 창을 닫도록 요청하려면 true
		 */
		static void SetShouldClose(bool newShouldClose);

		/**
		 * @brief 메인 창의 제목을 반환합니다.
		 * @return 메인 창에 설정된 제목
		 */
		[[nodiscard]] static LPCWSTR GetTitle();

		/**
		 * @brief 지정한 문자열로 메인 창의 제목을 변경합니다.
		 * @param[in] newTitle 메인 창에 표시할 새 제목
		 */
		static void SetTitle(LPCWSTR newTitle);

		/**
		 * @brief 창 스타일을 반환합니다.
		 * @return 창 스타일
		 */
		[[nodiscard]] static DWORD GetWindowStyle();

		/**
		 * @brief 창 확장 스타일을 반환합니다.
		 * @return 창 확장 스타일
		 */
		[[nodiscard]] static DWORD GetWindowExStyle();

		/**
		 * @brief 설정에 따라 렌더링 창을 생성합니다.
		 * @param[in] newOptions 옵션
		 * @return 창의 생성 및 초기화 성공 여부
		 */
		static bool Initialize(const Options& newOptions);

		/**
		 * @brief 대기 중인 윈도우 메시지를 꺼내어 창 프로시저로 전달합니다.
		 */
		static void PollEvent();

		/**
		 * @brief 생성한 창과 창 클래스 등록을 해제하고 종료합니다.
		 */
		static void Terminate();

	private:
		/**
		 * @brief 창으로 전달된 윈도우 메시지를 처리하는 콜백 프로시저입니다.
		 * @param newHWnd 메시지를 받은 창 핸들
		 * @param uMsg 메시지 식별자
		 * @param wParam 추가 메시지 정보(WPARAM)
		 * @param lParam 추가 메시지 정보(LPARAM)
		 * @return 해당 창 메시지의 처리 결과
		 */
		static LRESULT CALLBACK WndProc(HWND newHWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

		/**
		 * @brief 옵션.
		 */
		static Options options;

		/**
		 * @brief 생성된 Win32 창 핸들.
		 */
		static HWND hWnd;

		/**
		 * @brief 닫기 여부.
		 */
		static bool shouldClose;
	};
}
