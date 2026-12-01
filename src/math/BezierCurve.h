#pragma once
#include <vector>
#include <algorithm>
#include "Vector3.h"

// 3D Bezier curve class. give a t, return the point on the curve
class BezierCurve {
private: 
	std::vector<Vector3> controlPoints;
	float BinomialCoefficient(const int& n, const int& k) const {
		if (k > n) {
			return 0;
		}

		if (k == 0 || k == n) {
			return 1;
		}
		float res = 1;
		for (int i = 0; i < k; ++i) {
			res *= (n - i);
			res /= (i + 1);
		}
		return res;
	}

public:
	BezierCurve(const std::vector<Vector3>& points) {
		controlPoints = points;
	}

	void SetControlPoints(const std::vector<Vector3>& points) {
		controlPoints = points;
	}

	void AddControlPoint(const Vector3& point) {
		controlPoints.push_back(point);
	}

	void ClearControlPoints() {
		controlPoints.clear();
	}

	Vector3 Evaluate(const float& t) const {
		float tClamped = std::clamp(t, 0.0f, 1.0f);
		float u = 1 - tClamped;
		int n = controlPoints.size() - 1;
		Vector3 point(0.0f, 0.0f, 0.0f);

		// when size is 3 or 4, use explicit formulas
		if (n == 2) {
			point = u * u * controlPoints[0] +
				2 * u * tClamped * controlPoints[1] +
				tClamped * tClamped * controlPoints[2];
			return point;
		}
		else if (n == 3) {
			point = u * u * u * controlPoints[0] + 
				3 * u * u * tClamped * controlPoints[1] +
				3 * u * tClamped * tClamped * controlPoints[2] +
				tClamped * tClamped * tClamped * controlPoints[3];
			return point;
		}

		// general Bezier curve evaluation using Bernstein polynomials
		for (int i = 0; i <= n; ++i) {
			float binomialCoeff = BinomialCoefficient(n, i);
			float term = binomialCoeff * pow(tClamped, i) * pow(1 - tClamped, n - i);
			point += controlPoints[i] * term;
		}
		return point;
	}

};