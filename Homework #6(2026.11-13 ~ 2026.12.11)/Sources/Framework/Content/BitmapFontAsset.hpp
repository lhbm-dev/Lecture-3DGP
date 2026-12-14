/**
 * @file
 * @brief 비트맵 글꼴 에셋과 아틀라스 및 글리프 데이터 형식을 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @struct FontAtlasData
	 * @brief 글꼴 아틀라스의 인덱스, 텍스처 경로 및 크기를 정의합니다.
	 */
	struct FontAtlasData final
	{
		/**
		 * @brief 글꼴 아틀라스 페이지 인덱스.
		 */
		I32 index = 0;

		/**
		 * @brief 글꼴의 글리프 이미지를 담은 텍스처 파일 경로.
		 */
		std::string texture;

		/**
		 * @brief 아틀라스 텍스처의 픽셀 너비.
		 */
		I32 width = 0;

		/**
		 * @brief 아틀라스 텍스처의 픽셀 높이.
		 */
		I32 height = 0;
	};

	/**
	 * @struct FontCharacterData
	 * @brief 한 글리프를 배치하고 샘플링하는 데 필요한 정보를 정의합니다.
	 */
	struct FontCharacterData final
	{
		/**
		 * @brief 해당 문자에 대응하는 유니코드 코드 포인트.
		 */
		U32 unicode = 0;

		/**
		 * @brief 글꼴 파일 내 글리프 인덱스.
		 */
		U32 glyphIndex = 0;

		/**
		 * @brief 해당 글리프가 포함된 아틀라스 페이지 인덱스.
		 */
		I32 atlasIndex = 0;

		/**
		 * @brief 문자 단위 배치 배율.
		 */
		F32 characterScale = 0.0f;

		/**
		 * @brief 글리프 원본 크기 배율.
		 */
		F32 glyphScale = 0.0f;

		/**
		 * @brief 아틀라스 내 글리프 원본 사각형 영역(x, y, 너비, 높이).
		 */
		std::array<F32, 4> glyphRect{};

		/**
		 * @brief 패딩을 포함한 텍스처 샘플링 사각형 영역(x, y, 너비, 높이).
		 */
		std::array<F32, 4> sampleRect{};

		/**
		 * @brief 아틀라스에서 해당 글리프를 샘플링할 최소 UV 좌표(u, v).
		 */
		std::array<F32, 2> uvMin{};

		/**
		 * @brief 아틀라스에서 해당 글리프를 샘플링할 최대 UV 좌표(u, v).
		 */
		std::array<F32, 2> uvMax{};

		/**
		 * @brief 화면에 그릴 글리프의 너비.
		 */
		F32 width = 0.0f;

		/**
		 * @brief 화면에 그릴 글리프의 높이.
		 */
		F32 height = 0.0f;

		/**
		 * @brief 문자 배치 기준점에서 글리프의 왼쪽까지의 가로 간격.
		 */
		F32 bearingX = 0.0f;

		/**
		 * @brief 문자 배치 기준선에서 글리프의 위쪽까지의 세로 간격.
		 */
		F32 bearingY = 0.0f;

		/**
		 * @brief 해당 문자를 배치한 뒤 다음 문자 기준점까지 이동할 거리.
		 */
		F32 advance = 0.0f;
	};

	/**
	 * @class BitmapFontAsset
	 * @brief 텍스트 배치에 필요한 글리프 정보와 비트맵 글꼴 메트릭을 제공합니다.
	 */
	class BitmapFontAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 원본 파일 경로로 해당 비트맵 글꼴 에셋을 생성합니다.
		 * @param[in] path 비트맵 글꼴 에셋의 원본 파일 경로
		 */
		explicit BitmapFontAsset(std::filesystem::path path) noexcept;

		/**
		 * @brief 글꼴 메타데이터에 기록된 글꼴 이름을 반환합니다.
		 * @return 글꼴 이름 문자열 참조
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 지정한 문자열로 글꼴 이름을 설정합니다.
		 * @param[in] value 새로 설정할 글꼴 이름
		 */
		void SetName(std::string&& value) noexcept;

		/**
		 * @brief 아틀라스 생성 시 사용된 글꼴 렌더링 모드 이름을 반환합니다.
		 * @return 글꼴 렌더링 모드 문자열 참조
		 */
		[[nodiscard]] const std::string& GetRenderMode() const noexcept;

		/**
		 * @brief 지정한 문자열로 글꼴 렌더링 모드를 설정합니다.
		 * @param[in] value 새로 설정할 글꼴 렌더링 모드 이름
		 */
		void SetRenderMode(std::string&& value) noexcept;

		/**
		 * @brief 해당 글꼴이 거리장으로 렌더링되는 형식인지 확인합니다.
		 * @return 글꼴의 거리장 사용 여부
		 */
		[[nodiscard]] bool IsDistanceField() const noexcept;

		/**
		 * @brief 해당 글꼴의 거리장 렌더링 사용 여부를 설정합니다.
		 * @param[in] value 거리장 렌더링 형식이면 참
		 */
		void SetDistanceField(bool value) noexcept;

		/**
		 * @brief 글꼴 아틀라스의 기준 포인트 크기를 반환합니다.
		 * @return 글꼴 기준 포인트 크기
		 */
		[[nodiscard]] F32 GetPointSize() const noexcept;

		/**
		 * @brief 글꼴 아틀라스의 기준 포인트 크기를 설정합니다.
		 * @param[in] value 새로 설정할 글꼴 기준 포인트 크기
		 */
		void SetPointSize(F32 value) noexcept;

		/**
		 * @brief 글꼴 페이스 메트릭에 적용하는 스케일을 반환합니다.
		 * @return 글꼴 페이스 스케일
		 */
		[[nodiscard]] F32 GetFaceScale() const noexcept;

		/**
		 * @brief 글꼴 페이스 메트릭에 적용할 스케일을 설정합니다.
		 * @param[in] value 새로 설정할 글꼴 페이스 스케일
		 */
		void SetFaceScale(F32 value) noexcept;

		/**
		 * @brief 텍스트 한 줄의 기준 높이를 반환합니다.
		 * @return 한 줄 높이
		 */
		[[nodiscard]] F32 GetLineHeight() const noexcept;

		/**
		 * @brief 텍스트 한 줄의 기준 높이를 설정합니다.
		 * @param[in] value 새로 설정할 한 줄 높이
		 */
		void SetLineHeight(F32 value) noexcept;

		/**
		 * @brief 기준선 위쪽 어센트 높이를 반환합니다.
		 * @return 기준선 위쪽 어센트 높이
		 */
		[[nodiscard]] F32 GetAscentLine() const noexcept;

		/**
		 * @brief 기준선 위쪽 어센트 높이를 설정합니다.
		 * @param[in] value 새로 설정할 어센트 높이
		 */
		void SetAscentLine(F32 value) noexcept;

		/**
		 * @brief 기준선 아래쪽 디센트 깊이를 반환합니다.
		 * @return 기준선 아래쪽 디센트 깊이
		 */
		[[nodiscard]] F32 GetDescentLine() const noexcept;

		/**
		 * @brief 기준선 아래쪽 디센트 깊이를 설정합니다.
		 * @param[in] value 새로 설정할 디센트 깊이
		 */
		void SetDescentLine(F32 value) noexcept;

		/**
		 * @brief 글리프 주변에 적용된 아틀라스 패딩(픽셀)을 반환합니다.
		 * @return 아틀라스 패딩 픽셀 수
		 */
		[[nodiscard]] I32 GetAtlasPadding() const noexcept;

		/**
		 * @brief 글리프 주변에 적용된 아틀라스 패딩(픽셀)을 설정합니다.
		 * @param[in] value 새로 설정할 아틀라스 패딩 픽셀 수
		 */
		void SetAtlasPadding(I32 value) noexcept;

		/**
		 * @brief 글꼴의 글리프를 저장하는 아틀라스 목록을 반환합니다.
		 * @return 해당 글꼴의 아틀라스 정보 목록
		 */
		[[nodiscard]] std::span<const FontAtlasData> GetAtlasData() const noexcept;

		/**
		 * @brief 지정한 목록으로 해당 글꼴의 아틀라스 정보를 교체합니다.
		 * @param[in] value 새로 설정할 아틀라스 정보 목록
		 */
		void SetAtlasData(std::vector<FontAtlasData>&& value) noexcept;

		/**
		 * @brief 글꼴에 등록된 문자 정보 목록을 반환합니다.
		 * @return 문자 코드와 글리프 배치 정보를 담은 목록
		 */
		[[nodiscard]] std::span<const FontCharacterData> GetCharacters() const noexcept;

		/**
		 * @brief 지정한 목록으로 글꼴에서 사용할 문자 정보를 교체합니다.
		 * @param[in] value 해당 글꼴에 등록할 문자 코드와 글리프 정보 목록
		 */
		void SetCharacters(std::vector<FontCharacterData>&& value) noexcept;

	private:
		/**
		 * @brief 글꼴 메타데이터에 기록된 글꼴 이름.
		 */
		std::string name;

		/**
		 * @brief 아틀라스 생성 시 사용된 글꼴 렌더링 모드 이름.
		 */
		std::string renderMode;

		/**
		 * @brief 거리장 렌더링 형식 여부.
		 */
		bool isDistanceField = false;

		/**
		 * @brief 글꼴 아틀라스의 기준 포인트 크기.
		 */
		F32 pointSize = 0.0f;

		/**
		 * @brief 글꼴 페이스 메트릭에 적용하는 스케일.
		 */
		F32 faceScale = 0.0f;

		/**
		 * @brief 텍스트 한 줄의 기준 높이.
		 */
		F32 lineHeight = 0.0f;

		/**
		 * @brief 기준선 위쪽 어센트 높이.
		 */
		F32 ascentLine = 0.0f;

		/**
		 * @brief 기준선 아래쪽 디센트 깊이.
		 */
		F32 descentLine = 0.0f;

		/**
		 * @brief 글리프 주변에 적용된 아틀라스 패딩 픽셀 수.
		 */
		I32 atlasPadding = 0;

		/**
		 * @brief 해당 글꼴의 아틀라스 페이지 정보 목록.
		 */
		std::vector<FontAtlasData> atlasData;

		/**
		 * @brief 해당 글꼴에 등록된 문자 코드와 글리프 배치 정보 목록.
		 */
		std::vector<FontCharacterData> characters;
	};

	inline BitmapFontAsset::BitmapFontAsset(std::filesystem::path path) noexcept
		: Asset(std::move(path))
	{
	}

	inline const std::string& BitmapFontAsset::GetName() const noexcept
	{
		return name;
	}

	inline void BitmapFontAsset::SetName(std::string&& value) noexcept
	{
		name = std::move(value);
	}

	inline const std::string& BitmapFontAsset::GetRenderMode() const noexcept
	{
		return renderMode;
	}

	inline void BitmapFontAsset::SetRenderMode(std::string&& value) noexcept
	{
		renderMode = std::move(value);
	}

	inline bool BitmapFontAsset::IsDistanceField() const noexcept
	{
		return isDistanceField;
	}

	inline void BitmapFontAsset::SetDistanceField(bool value) noexcept
	{
		isDistanceField = value;
	}

	inline F32 BitmapFontAsset::GetPointSize() const noexcept
	{
		return pointSize;
	}

	inline void BitmapFontAsset::SetPointSize(F32 value) noexcept
	{
		pointSize = value;
	}

	inline F32 BitmapFontAsset::GetFaceScale() const noexcept
	{
		return faceScale;
	}

	inline void BitmapFontAsset::SetFaceScale(F32 value) noexcept
	{
		faceScale = value;
	}

	inline F32 BitmapFontAsset::GetLineHeight() const noexcept
	{
		return lineHeight;
	}

	inline void BitmapFontAsset::SetLineHeight(F32 value) noexcept
	{
		lineHeight = value;
	}

	inline F32 BitmapFontAsset::GetAscentLine() const noexcept
	{
		return ascentLine;
	}

	inline void BitmapFontAsset::SetAscentLine(F32 value) noexcept
	{
		ascentLine = value;
	}

	inline F32 BitmapFontAsset::GetDescentLine() const noexcept
	{
		return descentLine;
	}

	inline void BitmapFontAsset::SetDescentLine(F32 value) noexcept
	{
		descentLine = value;
	}

	inline I32 BitmapFontAsset::GetAtlasPadding() const noexcept
	{
		return atlasPadding;
	}

	inline void BitmapFontAsset::SetAtlasPadding(I32 value) noexcept
	{
		atlasPadding = value;
	}

	inline std::span<const FontAtlasData> BitmapFontAsset::GetAtlasData() const noexcept
	{
		return atlasData;
	}

	inline void BitmapFontAsset::SetAtlasData(std::vector<FontAtlasData>&& value) noexcept
	{
		atlasData = std::move(value);
	}

	inline std::span<const FontCharacterData> BitmapFontAsset::GetCharacters() const noexcept
	{
		return characters;
	}

	inline void BitmapFontAsset::SetCharacters(std::vector<FontCharacterData>&& value) noexcept
	{
		characters = std::move(value);
	}
}
