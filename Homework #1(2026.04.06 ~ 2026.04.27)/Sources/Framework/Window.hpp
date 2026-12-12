#pragma once

namespace TUK
{
	/**
	 * @class Window
	 * @brief 윈도우 32비트 창과 메시지를 관리합니다.
	 */
	class Window final
	{
		/**
		 * @brief 창.
		 */
		STATIC_CLASS(Window)
	public:
		/**
		 * @struct Options
		 * @brief 초기화 시 사용할 구성을 정의합니다.
		 */
		struct Options final
		{
			/**
			 * @brief h 인스턴스.
			 */
			HINSTANCE hInstance;

			/**
			 * @brief 클래스 이름.
			 */
			LPCWSTR className;

			/**
			 * @brief `title`.
			 */
			LPCWSTR title;

			/**
			 * @brief X.
			 */
			float x;

			/**
			 * @brief Y.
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
		 * @param newShouldClose 메인 창을 닫도록 요청하려면 참
		 */
		static void SetShouldClose(bool newShouldClose);

		/**
		 * @brief 메인 창의 제목을 반환합니다.
		 * @return 메인 창에 설정된 제목
		 */
		[[nodiscard]] static LPCWSTR GetTitle();

		/**
		 * @brief 지정한 문자열로 메인 창의 제목을 변경합니다.
		 * @param newTitle 메인 창에 표시할 새 제목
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
		 * @brief 이벤트에 대해 상태를 확인합니다.
		 */
		static void PollEvent();

		/**
		 * @brief `Terminate`를 처리합니다.
		 */
		static void Terminate();

	private:
		/**
		 * @brief `WndProc`를 처리합니다.
		 * @param newHWnd 윈도우 32비트 창 핸들
		 * @param uMsg `uMsg`
		 * @param wParam W param
		 * @param lParam `lParam`
		 * @return 해당 창 메시지의 처리 결과
		 */
		static LRESULT CALLBACK WndProc(HWND newHWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

		/**
		 * @brief 옵션.
		 */
		static Options options;

		/**
		 * @brief 윈도우 32비트 창 핸들.
		 */
		static HWND hWnd;

		/**
		 * @brief 닫기 여부.
		 */
		static bool shouldClose;
	};
}
